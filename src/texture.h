#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/gl.h>

class Texture2D
{
public:
    // OpenGL texture ID.
    GLuint ID = 0;

    // Dimensions of the texture.
    unsigned int Width = 0;
    unsigned int Height = 0;

    // Texture formats.
    GLint InternalFormat = GL_RGBA;
    GLenum ImageFormat = GL_RGBA;

    // Texture wrapping options.
    GLint WrapS = GL_CLAMP_TO_EDGE;
    GLint WrapT = GL_CLAMP_TO_EDGE;

    // Texture filtering options.
    GLint FilterMin = GL_LINEAR;
    GLint FilterMag = GL_LINEAR;

    // Constructor and destructor.
    Texture2D() = default;
    ~Texture2D();

    // Prevent accidental copying of the OpenGL resource.
    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    // Allow ownership to be transferred.
    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    // Create the texture and upload pixel data.
    void Generate(
        unsigned int width,
        unsigned int height,
        const unsigned char* data
    );

    // Bind the texture for use.
    void Bind() const;
};

#endif