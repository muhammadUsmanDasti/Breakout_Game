#include "sprite_renderer.h"

#include <glm/gtc/matrix_transform.hpp>


// Constructor.
SpriteRenderer::SpriteRenderer(Shader& shader)
    : shader(&shader)
{
    initRenderData();
}


// Destructor.
SpriteRenderer::~SpriteRenderer()
{
    if (quadVBO != 0)
    {
        glDeleteBuffers(1, &quadVBO);
    }

    if (quadVAO != 0)
    {
        glDeleteVertexArrays(1, &quadVAO);
    }
}


// Create the geometry used by every sprite.
void SpriteRenderer::initRenderData()
{
    // Each vertex contains:
    // position X, position Y, texture U, texture V.

    float vertices[] =
    {
        // Position       // Texture coordinates

        0.0f, 1.0f,        0.0f, 1.0f,
        1.0f, 0.0f,        1.0f, 0.0f,
        0.0f, 0.0f,        0.0f, 0.0f,

        0.0f, 1.0f,        0.0f, 1.0f,
        1.0f, 1.0f,        1.0f, 1.0f,
        1.0f, 0.0f,        1.0f, 0.0f
    };

    // Generate the VAO and VBO.
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    // Bind the VAO.
    glBindVertexArray(quadVAO);

    // Upload the vertices to the GPU.
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    // Each vertex has four floats.
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        0,
        4,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        nullptr
    );

    // Unbind.
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}


// Draw a sprite.
void SpriteRenderer::DrawSprite(
    Texture2D& texture,
    glm::vec2 position,
    glm::vec2 size,
    float rotate,
    glm::vec3 color
)
{
    // 1. Activate the shader.
    shader->Use();

    // 2. Create the model matrix.
    glm::mat4 model(1.0f);

    // Position the sprite.
    model = glm::translate(
        model,
        glm::vec3(position, 0.0f)
    );

    // Move the origin to the center of the sprite.
    model = glm::translate(
        model,
        glm::vec3(
            0.5f * size.x,
            0.5f * size.y,
            0.0f
        )
    );

    // Rotate the sprite around its center.
    model = glm::rotate(
        model,
        glm::radians(rotate),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    // Move the origin back to the top-left corner.
    model = glm::translate(
        model,
        glm::vec3(
            -0.5f * size.x,
            -0.5f * size.y,
            0.0f
        )
    );

    // Scale the unit quad to the requested size.
    model = glm::scale(
        model,
        glm::vec3(size, 1.0f)
    );

    // 3. Send the matrices and color to the shader.
    shader->SetMatrix4("model", model);

    shader->SetVector3f(
        "spriteColor",
        color.x,
        color.y,
        color.z
    );

    // 4. Bind the texture to texture unit zero.
    glActiveTexture(GL_TEXTURE0);
    texture.Bind();

    // 5. Draw the two triangles.
    glBindVertexArray(quadVAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        6
    );

    glBindVertexArray(0);
}