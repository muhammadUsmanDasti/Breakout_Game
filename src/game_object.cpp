#include "game_object.h"


// Default constructor.
GameObject::GameObject()
    : Position(0.0f, 0.0f),
      Size(1.0f, 1.0f),
      Velocity(0.0f, 0.0f),
      Color(1.0f, 1.0f, 1.0f),
      Rotation(0.0f),
      IsSolid(false),
      Destroyed(false),
      Sprite(nullptr)
{
}


// Parameterized constructor.
GameObject::GameObject(
    glm::vec2 position,
    glm::vec2 size,
    Texture2D& sprite,
    glm::vec3 color,
    glm::vec2 velocity
)
    : Position(position),
      Size(size),
      Velocity(velocity),
      Color(color),
      Rotation(0.0f),
      IsSolid(false),
      Destroyed(false),
      Sprite(&sprite)
{
}


// Draw the object.
void GameObject::Draw(SpriteRenderer& renderer) const
{
    if (Sprite != nullptr && Sprite->ID != 0)
    {
        renderer.DrawSprite(
            *Sprite,
            Position,
            Size,
            Rotation,
            Color
        );
    }
}