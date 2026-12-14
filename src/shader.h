#ifndef SHADER_H
#define SHADER_H

#include <glad/gl.h>
#include <glm/mat4x4.hpp>

class Shader
{
public:
    // OpenGL handle for the linked shader program.
    GLuint ID = 0;

    Shader() = default;
    ~Shader();

    // A shader program should not be copied because
    // the class manages an OpenGL resource.
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Allow ownership of the program to be transferred.
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    // Compile and link shader source code.
    bool Compile(
        const char* vertexSource,
        const char* fragmentSource,
        const char* geometrySource = nullptr
    );

    // Activate this shader program.
    Shader& Use();

    // Uniform helper functions.
    Shader& SetInteger(
        const char* name,
        int value,
        bool useShader = false
    );

    Shader& SetVector3f(
        const char* name,
        float x,
        float y,
        float z,
        bool useShader = false
    );

    Shader& SetVector4f(
        const char* name,
        float x,
        float y,
        float z,
        float w,
        bool useShader = false
    );

    Shader& SetMatrix4(
        const char* name,
        const glm::mat4& matrix,
        bool useShader = false
    );
};

#endif