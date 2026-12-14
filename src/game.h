#ifndef GAME_H
#define GAME_H

#include <memory>
#include <vector>
#include "sprite_renderer.h"
#include "game_level.h"
#include "game_object.h"
#include "ball_object.h"

enum GameState
{
    GAME_ACTIVE,
    GAME_MENU,
    GAME_WIN
};


class Game
{
public:

    GameState State;
    bool Keys[1024];

    unsigned int Width;
    unsigned int Height;

    
    // All available levels.
    std::vector<GameLevel> Levels;

    // Index of the currently active level.
    unsigned int Level = 0;

    Game(unsigned int width, unsigned int height);
    ~Game();

    void Init();
    void ProcessInput(float dt);
    void Update(float dt);
    void Render();

    bool IsInitialized() const;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

private:
    std::unique_ptr<SpriteRenderer> Renderer;
    bool initialized = false;
    GameObject Player;
    BallObject Ball;
    void DoCollisions();
    void ResetLevel();
    void ResetPlayer();
};

#endif