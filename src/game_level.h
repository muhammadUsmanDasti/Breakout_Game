#ifndef GAME_LEVEL_H
#define GAME_LEVEL_H

#include <vector>
#include <string>

#include "game_object.h"
#include "resource_manager.h"


class GameLevel
{
public:

    // All bricks belonging to this level.
    std::vector<GameObject> Bricks;

    GameLevel() = default;

    // Load a level from a text file.
    bool Load(
        const std::string& file,
        unsigned int levelWidth,
        unsigned int levelHeight
    );

    // Render the level.
    void Draw(SpriteRenderer& renderer) const;

    // Check whether all destructible bricks are destroyed.
    bool IsCompleted() const;

private:

    // Build the level from the loaded matrix.
    void init(
        const std::vector<std::vector<unsigned int>>& tileData,
        unsigned int levelWidth,
        unsigned int levelHeight
    );
};

#endif