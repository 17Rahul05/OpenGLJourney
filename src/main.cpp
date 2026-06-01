#include <iostream>
#include <filesystem>
#include <cmath>
#include <algorithm>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Camera.h"
#include "TextureHelper.h"
#include "Vertices.h"

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

Camera camera;
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) 
{
    if (firstMouse) 
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) 
{
    camera.ProcessMouseScroll((float)yoffset);
}

void processInput(GLFWwindow* window, float& alpha)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        alpha = std::min(1.0f, alpha + 0.5f * deltaTime);

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        alpha = std::max(0.0f, alpha - 0.5f * deltaTime);

    camera.ProcessKeyboard(window, deltaTime);
}

void renderScene(Shader& myshader, unsigned int VAO, unsigned int* texture, float alpha, float currentFrame, float aspect)
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture[0]);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture[1]);

    myshader.setFloat("mixval", alpha);
    
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(camera.fov), aspect, 0.1f, 100.0f);

    myshader.setMat4("view", view);
    myshader.setMat4("projection", projection);

    glBindVertexArray(VAO);

    glm::mat4 sun = glm::mat4(1.0f);
    sun = glm::translate(sun, glm::vec3(0.0f, 0.0f, 0.0f));
    glm::mat4 rotatingSun = glm::rotate(sun, glm::radians(50.0f * currentFrame), glm::vec3(1.0f, 0.3f, 0.5f));
    rotatingSun = glm::scale(rotatingSun, glm::vec3(2.0f, 2.0f, 2.0f));
    myshader.setMat4("model", rotatingSun);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glm::mat4 earth = glm::rotate(sun, glm::radians(10.0f * currentFrame), glm::vec3(0.0f, 1.0f, 0.0f));
    earth = glm::translate(earth, glm::vec3(5.0f, 0.0f, 0.0f));
    glm::mat4 rotatingEarth = glm::rotate(earth, glm::radians(50.0f * currentFrame), glm::vec3(1.0f, 0.3f, 0.5f));
    myshader.setMat4("model", rotatingEarth);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glm::mat4 moon = glm::rotate(earth, glm::radians(20.0f * currentFrame), glm::vec3(0.0f, 1.0f, 0.0f));
    moon = glm::translate(moon, glm::vec3(1.5f, 0.0f, 0.0f));
    moon = glm::rotate(moon, glm::radians(50.0f * currentFrame), glm::vec3(1.0f, 0.3f, 0.5f));
    moon = glm::scale(moon, glm::vec3(0.5f, 0.5f, 0.5f));
    myshader.setMat4("model", moon);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(0);
}

int main()
{
    std::cout << "Setting up window..." << std::endl;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Panel", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW Window\n";
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    std::cout << "Vendor: " << glGetString(GL_VENDOR) << "\n";
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << "\n";

    int nrAttributes;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    std::cout << "Max Vertex Attributes Supported: " << nrAttributes << "\n";
    std::cout << "Current Path: " << std::filesystem::current_path() << "\n\n";

    std::cout << "Compiling shaders..." << std::endl;
    Shader myshader("shaders/shader.vs", "shaders/shader.fs");
    if (myshader.ID == 0) 
    {
        std::cout << "CRITICAL ERROR: Shader failed to compile or link!\n";
        glfwTerminate();
        return -1;
    }

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    std::cout << "Setting up textures..." << std::endl;
    unsigned int texture[2];
    texture[0] = loadTexture("textures/container.jpg");
    texture[1] = loadTexture("textures/dp2.jpeg");

    glEnable(GL_DEPTH_TEST);

    myshader.use();
    myshader.setInt("texture0", 0);
    myshader.setInt("texture1", 1);

    float alpha = 0.0f;

    std::cout << "Starting render loop..." << std::endl;
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, alpha);
        
        int screenWidth, screenHeight;
        glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
        if (!screenHeight) screenHeight = 1;
        float aspect = (float)screenWidth / (float)screenHeight;

        renderScene(myshader, VAO, texture, alpha, currentFrame, aspect);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    glfwTerminate();
    return 0;
}