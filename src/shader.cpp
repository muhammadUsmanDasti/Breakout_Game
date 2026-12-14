#include "shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <iostream>


namespace
{
    // Compile one shader stage.
    GLuint CompileShaderStage(
        GLenum shaderType,
        const char* source
    )
    {
        GLuint shader = glCreateShader(shaderType);

        if (shader == 0)
        {
            std::cerr << "Failed to create shader!\n";
            return 0;
        }

        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = 0;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (!success)
        {
            char infoLog[1024];

            glGetShaderInfoLog(
                shader,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            std::cerr
                << "Shader compilation failed:\n"
                << infoLog << '\n';

            glDeleteShader(shader);

            return 0;
        }

        return shader;
    }
}


// Destructor: release the OpenGL shader program.
Shader::~Shader()
{
    if (ID != 0)
    {
        glDeleteProgram(ID);
        ID = 0;
    }
}


// Move constructor.
Shader::Shader(Shader&& other) noexcept
    : ID(other.ID)
{
    other.ID = 0;
}


// Move assignment operator.
Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        if (ID != 0)
        {
            glDeleteProgram(ID);
        }

        ID = other.ID;
        other.ID = 0;
    }

    return *this;
}


// Compile and link the shader program.
bool Shader::Compile(
    const char* vertexSource,
    const char* fragmentSource,
    const char* geometrySource
)
{
    // Release any program currently owned by this object.
    if (ID != 0)
    {
        glDeleteProgram(ID);
        ID = 0;
    }

    // Compile the vertex shader.
    GLuint vertex = CompileShaderStage(
        GL_VERTEX_SHADER,
        vertexSource
    );

    if (vertex == 0)
    {
        return false;
    }

    // Compile the fragment shader.
    GLuint fragment = CompileShaderStage(
        GL_FRAGMENT_SHADER,
        fragmentSource
    );

    if (fragment == 0)
    {
        glDeleteShader(vertex);
        return false;
    }

    // Geometry shaders are optional.
    GLuint geometry = 0;

    if (geometrySource != nullptr)
    {
        geometry = CompileShaderStage(
            GL_GEOMETRY_SHADER,
            geometrySource
        );

        if (geometry == 0)
        {
            glDeleteShader(vertex);
            glDeleteShader(fragment);

            return false;
        }
    }

    // Create the shader program.
    GLuint program = glCreateProgram();

    if (program == 0)
    {
        std::cerr << "Failed to create shader program!\n";

        glDeleteShader(vertex);
        glDeleteShader(fragment);

        if (geometry != 0)
        {
            glDeleteShader(geometry);
        }

        return false;
    }

    // Attach the compiled shader stages.
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    if (geometry != 0)
    {
        glAttachShader(program, geometry);
    }

    // Link the stages into one shader program.
    glLinkProgram(program);

    GLint success = 0;

    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[1024];

        glGetProgramInfoLog(
            program,
            sizeof(infoLog),
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader linking failed:\n"
            << infoLog << '\n';
    }

    // The individual shader objects are no longer
    // needed after the link attempt.
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (geometry != 0)
    {
        glDeleteShader(geometry);
    }

    if (!success)
    {
        glDeleteProgram(program);
        return false;
    }

    // The Shader object now owns the linked program.
    ID = program;

    return true;
}


// Activate the shader program.
Shader& Shader::Use()
{
    glUseProgram(ID);

    return *this;
}


// Set an integer uniform.
Shader& Shader::SetInteger(
    const char* name,
    int value,
    bool useShader
)
{
    if (useShader)
    {
        Use();
    }

    GLint location = glGetUniformLocation(ID, name);

    glUniform1i(location, value);

    return *this;
}


// Set a vec3 uniform.
Shader& Shader::SetVector3f(
    const char* name,
    float x,
    float y,
    float z,
    bool useShader
)
{
    if (useShader)
    {
        Use();
    }

    GLint location = glGetUniformLocation(ID, name);

    glUniform3f(location, x, y, z);

    return *this;
}


// Set a vec4 uniform.
Shader& Shader::SetVector4f(
    const char* name,
    float x,
    float y,
    float z,
    float w,
    bool useShader
)
{
    if (useShader)
    {
        Use();
    }

    GLint location = glGetUniformLocation(ID, name);

    glUniform4f(location, x, y, z, w);

    return *this;
}


// Set a mat4 uniform.
Shader& Shader::SetMatrix4(
    const char* name,
    const glm::mat4& matrix,
    bool useShader
)
{
    if (useShader)
    {
        Use();
    }

    GLint location = glGetUniformLocation(ID, name);

    glUniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        glm::value_ptr(matrix)
    );

    return *this;
}