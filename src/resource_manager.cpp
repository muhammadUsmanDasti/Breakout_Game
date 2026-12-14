#include "resource_manager.h"

// stb_image implementation must appear in exactly one
// source file in the project.
#define STB_IMAGE_IMPLEMENTATION
#include "../external/stb_image.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>


// Define the static resource maps.
std::map<std::string, Shader> ResourceManager::Shaders;
std::map<std::string, Texture2D> ResourceManager::Textures;


namespace
{
    // Read a text file and return its contents.
    std::string readTextFile(const std::string& path)
    {
        std::ifstream file(path);

        if (!file)
        {
            throw std::runtime_error(
                "Could not open file: " + path
            );
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        return buffer.str();
    }
}


// ---------------------------------------------------------
// SHADERS
// ---------------------------------------------------------

Shader& ResourceManager::LoadShader(
    const std::string& vertexPath,
    const std::string& fragmentPath,
    const char* geometryPath,
    const std::string& name
)
{
    // Load and compile the shader before storing it.
    Shader shader = loadShaderFromFile(
        vertexPath,
        fragmentPath,
        geometryPath
    );

    // Store the shader under the supplied name.
    auto result = Shaders.insert_or_assign(
        name,
        std::move(shader)
    );

    return result.first->second;
}


Shader& ResourceManager::GetShader(const std::string& name)
{
    auto it = Shaders.find(name);

    if (it == Shaders.end())
    {
        throw std::runtime_error(
            "Shader not found: " + name
        );
    }

    return it->second;
}


Shader ResourceManager::loadShaderFromFile(
    const std::string& vertexPath,
    const std::string& fragmentPath,
    const char* geometryPath
)
{
    // Read the vertex and fragment shader files.
    std::string vertexCode = readTextFile(vertexPath);
    std::string fragmentCode = readTextFile(fragmentPath);

    std::string geometryCode;
    const char* geometrySource = nullptr;

    // A geometry shader is optional.
    if (geometryPath != nullptr)
    {
        geometryCode = readTextFile(geometryPath);
        geometrySource = geometryCode.c_str();
    }

    // Compile and link the shaders.
    Shader shader;

    if (!shader.Compile(
            vertexCode.c_str(),
            fragmentCode.c_str(),
            geometrySource))
    {
        throw std::runtime_error(
            "Failed to compile or link shader files: "
            + vertexPath + " and " + fragmentPath
        );
    }

    return shader;
}


// ---------------------------------------------------------
// TEXTURES
// ---------------------------------------------------------

Texture2D& ResourceManager::LoadTexture(
    const std::string& path,
    bool alpha,
    const std::string& name,
    bool flipVertically
)
{
    // Load the image and create the OpenGL texture.
    Texture2D texture = loadTextureFromFile(
        path,
        alpha,
        flipVertically
    );

    // Store the texture under the supplied name.
    auto result = Textures.insert_or_assign(
        name,
        std::move(texture)
    );

    return result.first->second;
}


Texture2D& ResourceManager::GetTexture(const std::string& name)
{
    auto it = Textures.find(name);

    if (it == Textures.end())
    {
        throw std::runtime_error(
            "Texture not found: " + name
        );
    }

    return it->second;
}


Texture2D ResourceManager::loadTextureFromFile(
    const std::string& path,
    bool alpha,
    bool flipVertically
)
{
    // Configure the output pixel orientation.
    stbi_set_flip_vertically_on_load(
        flipVertically ? 1 : 0
    );

    int width = 0;
    int height = 0;
    int originalChannels = 0;

    // Request three channels for RGB or four for RGBA.
    const int desiredChannels = alpha
        ? STBI_rgb_alpha
        : STBI_rgb;

    unsigned char* image = stbi_load(
        path.c_str(),
        &width,
        &height,
        &originalChannels,
        desiredChannels
    );

    if (image == nullptr)
    {
        const char* reason = stbi_failure_reason();

        throw std::runtime_error(
            "Failed to load image: " + path
            + ". Reason: "
            + (reason != nullptr ? reason : "unknown")
        );
    }

    // Create the Texture2D object.
    Texture2D texture;

    if (alpha)
    {
        texture.InternalFormat = GL_RGBA;
        texture.ImageFormat = GL_RGBA;
    }
    else
    {
        texture.InternalFormat = GL_RGB;
        texture.ImageFormat = GL_RGB;
    }

    // Upload the pixels to OpenGL.
    texture.Generate(
        static_cast<unsigned int>(width),
        static_cast<unsigned int>(height),
        image
    );

    // Release the CPU-side image data.
    stbi_image_free(image);

    if (texture.ID == 0)
    {
        throw std::runtime_error(
            "Failed to create OpenGL texture: " + path
        );
    }

    return texture;
}


// ---------------------------------------------------------
// RESOURCE CLEANUP
// ---------------------------------------------------------

void ResourceManager::Clear()
{
    // Texture2D and Shader destructors release their
    // respective OpenGL resources.
    //
    // This function must be called while the OpenGL
    // context is still valid.

    Textures.clear();
    Shaders.clear();
}