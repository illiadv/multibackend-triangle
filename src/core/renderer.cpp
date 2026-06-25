#include "renderer.hpp"
#include "glad/gl.h"
#include <stdio.h>

Renderer::Renderer()
{
    const float vertices[] = {
	-0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
	 0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
	 0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f
    };

    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    const char *vertexShaderSource =
	"#version 460 core\n"
	"layout (location = 0) in vec3 aTexCoord;\n"
	"layout (location = 1) in vec3 aColor;\n"
	"out vec3 color;\n"
	"void main() {\n"
	"gl_Position = vec4(aTexCoord, 1.0f);\n"
	"color = aColor;\n"
	"}\n";

    const char *fragmentShaderSource =
	"#version 460 core\n"
	"in vec3 color;\n"
	"out vec4 fragColor;\n"
	"void main() {\n"
	"fragColor = vec4(color, 1.0f);\n"
	"}\n";

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vertexShader, 1, &vertexShaderSource, 0);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, 0);

    glCompileShader(vertexShader);
    int  success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
	glGetShaderInfoLog(vertexShader, 512, 0, infoLog);
	printf("Vertex shader compilation failed!\n%s\n", infoLog);
    }

    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
	glGetShaderInfoLog(fragmentShader, 512, 0, infoLog);
	printf("Fragment shader compilation failed!\n%s\n", infoLog);
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
	glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
	printf("Shader program linking failed!\n%s\n", infoLog);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Renderer::Draw()
{
    glClearColor(0.0f, 0.25f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}
