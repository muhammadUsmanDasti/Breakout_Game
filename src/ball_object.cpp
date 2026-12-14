#include "ball_object.h"


// Default constructor.
BallObject::BallObject()
    : GameObject(),
      Radius(12.5f),
      Stuck(true)
{
}


// Parameterized constructor.
BallObject::BallObject(
    glm::vec2 position,
    float radius,
    glm::vec2 velocity,
    Texture2D& sprite
)
    : GameObject(
        position,
        glm::vec2(radius * 2.0f, radius * 2.0f),
        sprite,
        glm::vec3(1.0f),
        velocity
    ),
      Radius(radius),
      Stuck(true)
{
}


// Move the ball and check wall collisions.
glm::vec2 BallObject::Move(
    float dt,
    unsigned int window_width
)
{
    if (!Stuck)
    {
        // Update ball position.
        Position += Velocity * dt;

        // Left wall collision.
        if (Position.x <= 0.0f)
        {
            Velocity.x = -Velocity.x;
            Position.x = 0.0f;
        }

        // Right wall collision.
        else if (Position.x + Size.x >= window_width)
        {
            Velocity.x = -Velocity.x;
            Position.x = window_width - Size.x;
        }

        // Top wall collision.
        if (Position.y <= 0.0f)
        {
            Velocity.y = -Velocity.y;
            Position.y = 0.0f;
        }
    }

    return Position;
}


// Reset ball position and velocity.
void BallObject::Reset(
    glm::vec2 position,
    glm::vec2 velocity
)
{
    Position = position;
    Velocity = velocity;

    Stuck = true;
}