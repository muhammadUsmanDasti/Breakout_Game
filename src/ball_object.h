#ifndef BALL_OBJECT_H
#define BALL_OBJECT_H

#include "game_object.h"


class BallObject : public GameObject
{
public:

    // Ball-specific state.
    float Radius;
    bool Stuck;

    // Constructors.
    BallObject();

    BallObject(
        glm::vec2 position,
        float radius,
        glm::vec2 velocity,
        Texture2D& sprite
    );

    // Move the ball and handle wall collisions.
    glm::vec2 Move(
        float dt,
        unsigned int window_width
    );

    // Reset ball position and velocity.
    void Reset(
        glm::vec2 position,
        glm::vec2 velocity
    );
};

#endif