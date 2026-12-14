#ifndef SPRITE_RENDERER_H
#define SPRITE_RENDERER_H

#include <glad/gl.h>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "shader.h"
#include "texture.h"


class SpriteRenderer
{
public:
    explicit SpriteRenderer(Shader& shader);

    ~SpriteRenderer();

    // This class owns OpenGL buffers, so copying is prohibited.
    SpriteRenderer(const SpriteRenderer&) = delete;
    SpriteRenderer& operator=(const SpriteRenderer&) = delete;

    void DrawSprite(
        Texture2D& texture,
        glm::vec2 position,
        glm::vec2 size = glm::vec2(10.0f, 10.0f),
        float rotate = 0.0f,
        glm::vec3 color = glm::vec3(1.0f)
    );

private:
    // ResourceManager owns the shader.
    // We only keep a pointer to the existing shader.
    Shader* shader;

    GLuint quadVAO = 0;
    GLuint quadVBO = 0;

    void initRenderData();
};

#endif