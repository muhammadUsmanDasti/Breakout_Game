#include "game.h"
#include "resource_manager.h"
#include <tuple>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <exception>
#include <iostream>
#include <string>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <algorithm>

namespace
{
    // Initial size of the player paddle.
    const glm::vec2 PLAYER_SIZE(100.0f, 20.0f);

    // Movement speed of the player paddle.
    constexpr float PLAYER_VELOCITY = 500.0f;

    // Ball properties.
    const glm::vec2 INITIAL_BALL_VELOCITY(100.0f, -350.0f);
    constexpr float BALL_RADIUS = 12.5f;

    // AABB - AABB collision detection.
    bool CheckCollision(
        const GameObject& one,
        const GameObject& two
    )
    {
        // Check horizontal overlap.
        bool collisionX =
            one.Position.x + one.Size.x >= two.Position.x &&
            two.Position.x + two.Size.x >= one.Position.x;

        // Check vertical overlap.
        bool collisionY =
            one.Position.y + one.Size.y >= two.Position.y &&
            two.Position.y + two.Size.y >= one.Position.y;

        // Collision occurs only if both axes overlap.
        return collisionX && collisionY;
    }

    enum Direction
    {
        UP,
        RIGHT,
        DOWN,
        LEFT
    };
    // Forward declaration.
    Direction VectorDirection(glm::vec2 target);
    
    using Collision = std::tuple<
        bool,
        Direction,
        glm::vec2
    >;



    Collision CheckCollision(
        const BallObject& one,
        const GameObject& two
    )
    {
        // 1. Get the circle's center.
        glm::vec2 center(
            one.Position.x + one.Radius,
            one.Position.y + one.Radius
        );

        // 2. Calculate AABB half-extents.
        glm::vec2 aabbHalfExtents(
            two.Size.x / 2.0f,
            two.Size.y / 2.0f
        );

        // 3. Calculate AABB center.
        glm::vec2 aabbCenter(
            two.Position.x + aabbHalfExtents.x,
            two.Position.y + aabbHalfExtents.y
        );

        // 4. Difference between both centers.
        glm::vec2 difference = center - aabbCenter;

        // 5. Clamp the difference vector.
        glm::vec2 clamped = glm::clamp(
            difference,
            -aabbHalfExtents,
            aabbHalfExtents
        );

        // 6. Calculate the closest point.
        glm::vec2 closest = aabbCenter + clamped;

        // 7. Calculate the difference between
        // the closest point and circle center.
        difference = closest - center;

        // 8. Check whether a collision occurred.
        if (glm::length(difference) <= one.Radius)
        {
            return std::make_tuple(
                true,
                VectorDirection(difference),
                difference
            );
        }

        // No collision.
        return std::make_tuple(
            false,
            UP,
            glm::vec2(0.0f, 0.0f)
        );
    }
    
    

    Direction VectorDirection(glm::vec2 target)
    {
        glm::vec2 compass[] =
        {
            glm::vec2(0.0f, 1.0f),   // UP
            glm::vec2(1.0f, 0.0f),   // RIGHT
            glm::vec2(0.0f, -1.0f),  // DOWN
            glm::vec2(-1.0f, 0.0f)   // LEFT
        };

        // Prevent normalization of a zero-length vector.
        if (glm::length(target) < 0.0001f)
        {
            return UP;
        }

        float max = -1.0f;

        unsigned int best_match = 0;

        for (unsigned int i = 0; i < 4; i++)
        {
            float dot_product = glm::dot(
                glm::normalize(target),
                compass[i]
            );

            if (dot_product > max)
            {
                max = dot_product;
                best_match = i;
            }
        }

        return static_cast<Direction>(best_match);
    }
}


Game::Game(unsigned int width, unsigned int height)
    : State(GAME_ACTIVE),
      Keys{},
      Width(width),
      Height(height),
      Levels{},
      Level(0),
      Renderer(nullptr),
      initialized(false)
{
}

Game::~Game() = default;

void Game::Init()
{
    try
    {
        // 1. Load the sprite shader.
        ResourceManager::LoadShader(
            std::string(SHADER_DIR) + "/sprite.vert",
            std::string(SHADER_DIR) + "/sprite.frag",
            nullptr,
            "sprite"
        );

        // 2. Create the orthographic projection.
        glm::mat4 projection = glm::ortho(
            0.0f,
            static_cast<float>(Width),
            static_cast<float>(Height),
            0.0f,
            -1.0f,
            1.0f
        );

        // 3. Configure the sprite shader.
        Shader& spriteShader =
            ResourceManager::GetShader("sprite");

        spriteShader.Use().SetInteger("image", 0);

        spriteShader.SetMatrix4(
            "projection",
            projection
        );

        // 4. Load all textures.

        ResourceManager::LoadTexture(
            std::string(TEXTURE_DIR) + "/background.jpg",
            false,
            "background"
        );

        ResourceManager::LoadTexture(
            std::string(TEXTURE_DIR) + "/block.png",
            false,
            "block"
        );

        ResourceManager::LoadTexture(
            std::string(TEXTURE_DIR) + "/block_solid.png",
            false,
            "block_solid"
        );

        ResourceManager::LoadTexture(
            std::string(TEXTURE_DIR) + "/paddle.png",
            true,
            "paddle"
        );

        ResourceManager::LoadTexture(
            std::string(TEXTURE_DIR) + "/awesomeface.png",
            true,
            "face"
        );

        // 5. Create the sprite renderer.
        Renderer = std::make_unique<SpriteRenderer>(
            spriteShader
        );

        // 6. Load the four levels.
        Levels.clear();

        const std::vector<std::string> levelFiles =
        {
            std::string(LEVEL_DIR) + "/one.lvl",
            std::string(LEVEL_DIR) + "/two.lvl",
            std::string(LEVEL_DIR) + "/three.lvl",
            std::string(LEVEL_DIR) + "/four.lvl"
        };

        for (const std::string& file : levelFiles)
        {
            Levels.emplace_back();

            if (!Levels.back().Load(
                    file,
                    Width,
                    Height / 2))
            {
                throw std::runtime_error(
                    "Failed to load level: " + file
                );
            }
        }

        // 7. Select the starting level.
        Level = 3;

        // 8. Initialize the player paddle.
        glm::vec2 playerPos(
            Width / 2.0f - PLAYER_SIZE.x / 2.0f,
            Height - PLAYER_SIZE.y
        );

        Player = GameObject(
            playerPos,
            PLAYER_SIZE,
            ResourceManager::GetTexture("paddle")
        );

        // 9. Initialize the ball.
        glm::vec2 ballPos = playerPos + glm::vec2(
            PLAYER_SIZE.x / 2.0f - BALL_RADIUS,
            -2.0f * BALL_RADIUS
        );

        Ball = BallObject(
            ballPos,
            BALL_RADIUS,
            INITIAL_BALL_VELOCITY,
            ResourceManager::GetTexture("face")
        );

        // 10. Set background color.
        glClearColor(
            0.06f,
            0.07f,
            0.12f,
            1.0f
        );

        initialized = true;
    }
    catch (const std::exception& error)
    {
        std::cerr
            << "Game initialization failed: "
            << error.what()
            << '\n';

        Renderer.reset();
        Levels.clear();

        initialized = false;
    }
}


void Game::ProcessInput(float dt)
{
    if (State != GAME_ACTIVE)
        return;

    // Calculate paddle movement.
    float velocity = PLAYER_VELOCITY * dt;

    float direction = 0.0f;

    // Move left.
    if (Keys[GLFW_KEY_A] || Keys[GLFW_KEY_LEFT])
    {
        direction -= 1.0f;
    }

    // Move right.
    if (Keys[GLFW_KEY_D] || Keys[GLFW_KEY_RIGHT])
    {
        direction += 1.0f;
    }

    // Store the old paddle position.
    float oldX = Player.Position.x;

    // Calculate the maximum allowed horizontal position.
    float maxX = static_cast<float>(Width) - Player.Size.x;

    // Move the paddle without leaving the screen.
    Player.Position.x = std::clamp(
        Player.Position.x + direction * velocity,
        0.0f,
        maxX
    );

    // Calculate actual paddle displacement.
    float movement = Player.Position.x - oldX;

    // Keep the ball attached to the paddle.
    if (Ball.Stuck)
    {
        Ball.Position.x += movement;
    }

    // Release the ball when Space is pressed.
    if (Keys[GLFW_KEY_SPACE])
    {
        Ball.Stuck = false;
    }

    // Preserve manual level switching.
    if (!Levels.empty())
    {
        if (Keys[GLFW_KEY_1])
            Level = 0;

        if (Keys[GLFW_KEY_2] && Levels.size() > 1)
            Level = 1;

        if (Keys[GLFW_KEY_3] && Levels.size() > 2)
            Level = 2;

        if (Keys[GLFW_KEY_4] && Levels.size() > 3)
            Level = 3;
    }
}


void Game::DoCollisions()
{
    if (Levels.empty() || Level >= Levels.size())
        return;

    // Check collisions with all bricks.
    for (GameObject& box : Levels[Level].Bricks)
    {
        if (!box.Destroyed)
        {
            // Detect collision.
            Collision collision = CheckCollision(Ball, box);

            if (std::get<0>(collision))
            {
                // Destroy the brick if it isn't solid.
                if (!box.IsSolid)
                {
                    box.Destroyed = true;
                }

                // Obtain collision information.
                Direction dir = std::get<1>(collision);

                glm::vec2 diff_vector = std::get<2>(collision);

                // Horizontal collision.
                if (dir == LEFT || dir == RIGHT)
                {
                    Ball.Velocity.x = -Ball.Velocity.x;

                    // Calculate penetration.
                    float penetration =
                        Ball.Radius - std::abs(diff_vector.x);

                    // Reposition the ball.
                    if (dir == LEFT)
                    {
                        Ball.Position.x += penetration;
                    }
                    else
                    {
                        Ball.Position.x -= penetration;
                    }
                }
                else // Vertical collision.
                {
                    Ball.Velocity.y = -Ball.Velocity.y;

                    // Calculate penetration.
                    float penetration =
                        Ball.Radius - std::abs(diff_vector.y);

                    // Reposition the ball.
                    if (dir == UP)
                    {
                        Ball.Position.y -= penetration;
                    }
                    else
                    {
                        Ball.Position.y += penetration;
                    }
                }
            }
        }
    }


    // Check collision with the player paddle.
    Collision result = CheckCollision(Ball, Player);

    if (!Ball.Stuck && std::get<0>(result))
    {
        // Find the horizontal center of the paddle.
        float centerBoard =
            Player.Position.x + Player.Size.x / 2.0f;

        // Calculate how far the ball hit from the center.
        float distance =
            (Ball.Position.x + Ball.Radius) - centerBoard;

        // Normalize the impact position.
        float percentage =
            distance / (Player.Size.x / 2.0f);

        percentage = std::clamp(percentage, -1.0f, 1.0f);

        // Control how strongly the impact affects direction.
        float strength = 2.0f;

        // Preserve the original ball speed.
        glm::vec2 oldVelocity = Ball.Velocity;

        // Update horizontal velocity.
        Ball.Velocity.x =
            INITIAL_BALL_VELOCITY.x * percentage * strength;

        // Always send the ball upward.
        Ball.Velocity.y = -std::abs(Ball.Velocity.y);

        // Preserve the original speed.
        Ball.Velocity =
            glm::normalize(Ball.Velocity) *
            glm::length(oldVelocity);
    }
}



void Game::Update(float dt)
{
    if (!initialized || State != GAME_ACTIVE)
        return;

    // 1. Move the ball.
    Ball.Move(dt, Width);

    // 2. Resolve collisions.
    DoCollisions();

    // 3. Check whether the ball reached the bottom.
    if (Ball.Position.y >= Height)
    {
        ResetLevel();
        ResetPlayer();
    }
}



void Game::ResetLevel()
{
    if (Level >= Levels.size())
        return;

    const std::string levelFiles[] =
    {
        "one.lvl",
        "two.lvl",
        "three.lvl",
        "four.lvl"
    };

    std::string levelPath =
        std::string(LEVEL_DIR) + "/" + levelFiles[Level];

    if (!Levels[Level].Load(
            levelPath,
            Width,
            Height / 2))
    {
        std::cerr << "Failed to reset current level!\n";
    }
}


void Game::ResetPlayer()
{
    // Restore the paddle's original position.
    glm::vec2 playerPos(
        Width / 2.0f - PLAYER_SIZE.x / 2.0f,
        Height - PLAYER_SIZE.y
    );

    Player = GameObject(
        playerPos,
        PLAYER_SIZE,
        ResourceManager::GetTexture("paddle")
    );

    // Calculate the original ball position.
    glm::vec2 ballPos = playerPos + glm::vec2(
        PLAYER_SIZE.x / 2.0f - BALL_RADIUS,
        -2.0f * BALL_RADIUS
    );

    // Reset ball position, velocity, and stuck state.
    Ball.Reset(
        ballPos,
        INITIAL_BALL_VELOCITY
    );
}

void Game::Render()
{
    if (!initialized)
    {
        return;
    }

    glClear(GL_COLOR_BUFFER_BIT);

    if (State == GAME_ACTIVE &&
        Renderer &&
        !Levels.empty() &&
        Level < Levels.size())
    {
        // Draw the background.
        Renderer->DrawSprite(
            ResourceManager::GetTexture("background"),
            glm::vec2(0.0f, 0.0f),
            glm::vec2(
                static_cast<float>(Width),
                static_cast<float>(Height)
            )
        );

        // Draw the currently active level.
        Levels[Level].Draw(*Renderer);

        Player.Draw(*Renderer);

        // Draw ball.
        Ball.Draw(*Renderer);
    }
}


bool Game::IsInitialized() const
{
    return initialized;
}