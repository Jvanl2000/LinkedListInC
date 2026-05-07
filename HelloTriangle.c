#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>

int WINDOW_WIDTH = 600;
int WINDOW_HEIGHT = 600;

void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
unsigned int compileShader(GLenum shaderType, const char* source, const char* label);
unsigned int createShaderProgram(unsigned int vertexShader, unsigned int fragmentShader, const char* label);
unsigned int setupVAO(float* vertices, size_t size);

// Shader Source Code
const char *vertexShaderSource =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main() {\n"
    "    gl_Position = vec4(aPos, 1.0f);\n"
    "}\0";

const char *cyanFragmentShaderSource =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 ourColor;\n"
    "void main() {\n"
    "    FragColor = ourColor;\n"
    "}\0";

const char *redFragmentShaderSource =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 ourColor;\n"
    "void main() {\n"
    "    FragColor = ourColor;\n"
    "}\0";

int main() {
    // Initialize GLFW with OpenGL v3.3
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Hello Triangle!", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window!\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGL(glfwGetProcAddress)) {
        printf("Failed to load GLAD!\n");
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glClearColor(0.3f, 0.0f, 0.5f, 1.0f);

    // Triangle vertex data
    float leftTriangleVertices[] = {
        -0.5f,  0.5f, 0.0f, // Top
        -0.9f, -0.5f, 0.0f, // Bottom Left
        -0.1f, -0.5f, 0.0f  // Bottom Right
    };

    float rightTriangleVertices[] = {
         0.5f,  0.5f, 0.0f, // Top
         0.1f, -0.5f, 0.0f, // Bottom Left
         0.9f, -0.5f, 0.0f  // Bottom Right
    };

    // Compile shaders
    unsigned int vertexShader       = compileShader(GL_VERTEX_SHADER,   vertexShaderSource,       "Vertex");
    unsigned int cyanFragmentShader = compileShader(GL_FRAGMENT_SHADER, cyanFragmentShaderSource, "Cyan Fragment");
    unsigned int redFragmentShader  = compileShader(GL_FRAGMENT_SHADER, redFragmentShaderSource,  "Red Fragment");
    if (!vertexShader || !cyanFragmentShader || !redFragmentShader) {
        glfwTerminate();
        return -1;
    }

    // Link shader programs
    unsigned int cyanShaderProgram = createShaderProgram(vertexShader, cyanFragmentShader, "Cyan");
    unsigned int redShaderProgram  = createShaderProgram(vertexShader, redFragmentShader,  "Red");
    if (!cyanShaderProgram || !redShaderProgram) {
        glfwTerminate();
        return -1;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(cyanFragmentShader);
    glDeleteShader(redFragmentShader);

    // Set up VAOs
    unsigned int cyanVAO = setupVAO(leftTriangleVertices,  sizeof(leftTriangleVertices));
    unsigned int redVAO  = setupVAO(rightTriangleVertices, sizeof(rightTriangleVertices));

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        processInput(window);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(cyanShaderProgram);
        float time = glfwGetTime();
        float color = sin(time) / 2.0f + 0.5f;
        int vertexColorLocation = glGetUniformLocation(cyanShaderProgram, "ourColor");
        glUniform4f(vertexColorLocation, 0.0f, color, color, 1.0f);
        glBindVertexArray(cyanVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glUseProgram(redShaderProgram);
        vertexColorLocation = glGetUniformLocation(redShaderProgram, "ourColor");
        glUniform4f(vertexColorLocation, 1 - color, 0.0f, 0.2 * (1 - color), 1.0f);
        glBindVertexArray(redVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}

// Compiles a shader and returns its ID, or 0 on failure
unsigned int compileShader(GLenum shaderType, const char* source, const char* label) {
    unsigned int shader = glCreateShader(shaderType);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        printf("%s SHADER COMPILATION ERROR: %s\n", label, infoLog);
        return 0;
    }
    return shader;
}

// Links a shader program and returns its ID, or 0 on failure
unsigned int createShaderProgram(unsigned int vertexShader, unsigned int fragmentShader, const char* label) {
    unsigned int program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        printf("%s SHADER PROGRAM LINKING ERROR: %s\n", label, infoLog);
        return 0;
    }
    return program;
}

// Creates and returns a VAO with the given vertex data bound to it
unsigned int setupVAO(float* vertices, size_t size) {
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    return VAO;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, 1);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}