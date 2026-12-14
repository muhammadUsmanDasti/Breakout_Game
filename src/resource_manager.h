#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <map>
#include <string>

#include "shader.h"
#include "texture.h"


class ResourceManager
{
public:
    // Load a shader and store it under a name.
    static Shader& LoadShader(
        const std::string& vertexPath,
        const std::string& fragmentPath,
        const char* geometryPath,
        const std::string& name
    );

    // Retrieve a previously loaded shader.
    static Shader& GetShader(const std::string& name);

    // Load a texture and store it under a name.
    static Texture2D& LoadTexture(
        const std::string& path,
        bool alpha,
        const std::string& name,
        bool flipVertically = true
    );

    // Retrieve a previously loaded texture.
    static Texture2D& GetTexture(const std::string& name);

    // Release all loaded resources.
    static void Clear();


private:
    // Store resources by name.
    static std::map<std::string, Shader> Shaders;
    static std::map<std::string, Texture2D> Textures;

    // Internal loading functions.
    static Shader loadShaderFromFile(
        const std::string& vertexPath,
        const std::string& fragmentPath,
        const char* geometryPath
    );

    static Texture2D loadTextureFromFile(
        const std::string& path,
        bool alpha,
        bool flipVertically
    );
};

#endif