#include "texture.h"

#include <iostream>


// Destructor: release the OpenGL texture.
Texture2D::~Texture2D()
{
    if (ID != 0)
    {
        glDeleteTextures(1, &ID);
        ID = 0;
    }
}


// Move constructor.
Texture2D::Texture2D(Texture2D&& other) noexcept
    : ID(other.ID),
      Width(other.Width),
      Height(other.Height),
      InternalFormat(other.InternalFormat),
      ImageFormat(other.ImageFormat),
      WrapS(other.WrapS),
      WrapT(other.WrapT),
      FilterMin(other.FilterMin),
      FilterMag(other.FilterMag)
{
    // Transfer ownership to this object.
    other.ID = 0;
    other.Width = 0;
    other.Height = 0;
}


// Move assignment operator.
Texture2D& Texture2D::operator=(Texture2D&& other) noexcept
{
    if (this != &other)
    {
        // Release the texture currently owned by this object.
        if (ID != 0)
        {
            glDeleteTextures(1, &ID);
        }

        // Transfer the texture and its properties.
        ID = other.ID;
        Width = other.Width;
        Height = other.Height;

        InternalFormat = other.InternalFormat;
        ImageFormat = other.ImageFormat;

        WrapS = other.WrapS;
        WrapT = other.WrapT;

        FilterMin = other.FilterMin;
        FilterMag = other.FilterMag;

        // The other object no longer owns the texture.
        other.ID = 0;
        other.Width = 0;
        other.Height = 0;
    }

    return *this;
}


// Generate the texture.
void Texture2D::Generate(
    unsigned int width,
    unsigned int height,
    const unsigned char* data
)
{
    if (width == 0 || height == 0 || data == nullptr)
    {
        std::cerr
            << "Cannot generate texture: invalid dimensions or data.\n";

        return;
    }

    // Create the OpenGL texture if necessary.
    if (ID == 0)
    {
        glGenTextures(1, &ID);
    }

    if (ID == 0)
    {
        std::cerr << "Failed to create OpenGL texture!\n";
        return;
    }

    // Bind the texture.
    glBindTexture(GL_TEXTURE_2D, ID);

    // Save the current pixel alignment.
    GLint previousAlignment = 4;

    glGetIntegerv(
        GL_UNPACK_ALIGNMENT,
        &previousAlignment
    );

    // Allow tightly packed pixel rows, including RGB images
    // whose row lengths are not multiples of four bytes.
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Upload pixel data to the GPU.
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        InternalFormat,
        static_cast<GLsizei>(width),
        static_cast<GLsizei>(height),
        0,
        ImageFormat,
        GL_UNSIGNED_BYTE,
        data
    );

    // Restore the previous pixel alignment.
    glPixelStorei(
        GL_UNPACK_ALIGNMENT,
        previousAlignment
    );

    // Configure texture wrapping.
    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        WrapS
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        WrapT
    );

    // Configure texture filtering.
    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        FilterMin
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        FilterMag
    );

    // Remember the texture dimensions.
    Width = width;
    Height = height;

    // Unbind the texture.
    glBindTexture(GL_TEXTURE_2D, 0);
}


// Bind the texture.
void Texture2D::Bind() const
{
    glBindTexture(GL_TEXTURE_2D, ID);
}