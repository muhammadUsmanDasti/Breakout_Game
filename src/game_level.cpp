#include "game_level.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>


// Load a level from an external text file.
bool GameLevel::Load(
    const std::string& file,
    unsigned int levelWidth,
    unsigned int levelHeight
)
{
    // Remove the previous level.
    Bricks.clear();

    if (levelWidth == 0 || levelHeight == 0)
    {
        std::cerr << "Invalid level dimensions!\n";
        return false;
    }

    std::ifstream stream(file);

    if (!stream.is_open())
    {
        std::cerr << "Could not open level file: "
                  << file << '\n';

        return false;
    }

    std::vector<std::vector<unsigned int>> tileData;

    std::string line;

    unsigned int expectedWidth = 0;
    unsigned int lineNumber = 0;

    // Read the file line by line.
    while (std::getline(stream, line))
    {
        ++lineNumber;

        std::istringstream lineStream(line);

        std::vector<unsigned int> row;

        std::string token;

        // Read each number in the current row.
        while (lineStream >> token)
        {
            try
            {
                size_t processed = 0;

                unsigned long value = std::stoul(
                    token,
                    &processed
                );

                if (processed != token.size() ||
                    value > 1000)
                {
                    throw std::runtime_error("Invalid tile value");
                }

                row.push_back(
                    static_cast<unsigned int>(value)
                );
            }
            catch (const std::exception&)
            {
                std::cerr
                    << "Invalid tile value at line "
                    << lineNumber << ": "
                    << token << '\n';

                return false;
            }
        }

        // Ignore empty lines.
        if (row.empty())
        {
            continue;
        }

        // Ensure every row has the same number of columns.
        if (expectedWidth == 0)
        {
            expectedWidth = static_cast<unsigned int>(
                row.size()
            );
        }
        else if (row.size() != expectedWidth)
        {
            std::cerr
                << "Invalid level: inconsistent row width "
                << "at line " << lineNumber << '\n';

            return false;
        }

        tileData.push_back(row);
    }

    if (!stream.eof() && stream.fail())
    {
        std::cerr << "Error while reading level file!\n";
        return false;
    }

    if (tileData.empty())
    {
        std::cerr << "Level file is empty!\n";
        return false;
    }

    // Create the actual brick objects.
    try
    {
        init(tileData, levelWidth, levelHeight);
    }
    catch (const std::exception& error)
    {
        Bricks.clear();

        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}


// Render all bricks that haven't been destroyed.
void GameLevel::Draw(SpriteRenderer& renderer) const
{
    for (const GameObject& brick : Bricks)
    {
        if (!brick.Destroyed)
        {
            brick.Draw(renderer);
        }
    }
}


// Check whether the level has been completed.
bool GameLevel::IsCompleted() const
{
    for (const GameObject& brick : Bricks)
    {
        // Solid bricks do not prevent completion.
        if (!brick.IsSolid && !brick.Destroyed)
        {
            return false;
        }
    }

    return true;
}


// Convert the matrix into GameObjects.
void GameLevel::init(
    const std::vector<std::vector<unsigned int>>& tileData,
    unsigned int levelWidth,
    unsigned int levelHeight
)
{
    // Number of rows.
    unsigned int height =
        static_cast<unsigned int>(tileData.size());

    // Number of columns.
    unsigned int width =
        static_cast<unsigned int>(tileData[0].size());

    // Calculate individual brick dimensions.
    float unitWidth =
        levelWidth / static_cast<float>(width);

    float unitHeight =
        levelHeight / static_cast<float>(height);

    // Retrieve the textures only once.
    Texture2D& solidTexture =
        ResourceManager::GetTexture("block_solid");

    Texture2D& normalTexture =
        ResourceManager::GetTexture("block");


    // Process every cell in the matrix.
    for (unsigned int y = 0; y < height; ++y)
    {
        for (unsigned int x = 0; x < width; ++x)
        {
            unsigned int tileCode = tileData[y][x];

            // Zero means empty space.
            if (tileCode == 0)
            {
                continue;
            }

            // Calculate position and dimensions.
            glm::vec2 position(
                unitWidth * x,
                unitHeight * y
            );

            glm::vec2 size(
                unitWidth,
                unitHeight
            );


            // Case 1: Solid brick.
            if (tileCode == 1)
            {
                GameObject brick(
                    position,
                    size,
                    solidTexture,
                    glm::vec3(0.8f, 0.8f, 0.7f)
                );

                brick.IsSolid = true;

                Bricks.push_back(brick);
            }

            // Case 2: Destructible brick.
            else if (tileCode > 1)
            {
                glm::vec3 color(1.0f);

                switch (tileCode)
                {
                    case 2:
                        // Turquoise.
                        color = glm::vec3(0.10f, 0.85f, 0.80f);
                        break;

                    case 3:
                        // Electric blue.
                        color = glm::vec3(0.20f, 0.55f, 1.00f);
                        break;

                    case 4:
                        // Purple.
                        color = glm::vec3(0.65f, 0.35f, 0.95f);
                        break;

                    case 5:
                        // Neon pink.
                        color = glm::vec3(1.00f, 0.30f, 0.65f);
                        break;

                    case 6:
                        // Orange.
                        color = glm::vec3(1.00f, 0.60f, 0.15f);
                        break;

                    case 7:
                        // Lime green.
                        color = glm::vec3(0.45f, 0.90f, 0.25f);
                        break;
                }

                GameObject brick(
                    position,
                    size,
                    normalTexture,
                    color
                );

                Bricks.push_back(brick);
            }
        }
    }
}