#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "texture.h"
#include "sprite_renderer.h"


// Represents an individual object in the game.
class GameObject
{
public:

    // Object state.
    glm::vec2 Position;
    glm::vec2 Size;
    glm::vec2 Velocity;

    glm::vec3 Color;

    float Rotation;

    bool IsSolid;
    bool Destroyed;

    // Non-owning pointer to the object's texture.
    Texture2D* Sprite;

    // Constructors.
    GameObject();

    GameObject(
        glm::vec2 position,
        glm::vec2 size,
        Texture2D& sprite,
        glm::vec3 color = glm::vec3(1.0f),
        glm::vec2 velocity = glm::vec2(0.0f)
    );

    // Draw the object.
    void Draw(SpriteRenderer& renderer) const;
};

#endif