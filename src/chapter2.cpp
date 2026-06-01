#include <filesystem>
#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Camera.h"
#include "Shader.h"
#include "Vertices.h"

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

Camera camera;
float lastX = SCR_WIDTH  / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

bool firstMouse = true;

// Light Source Position
glm::vec3 lightPos(0.0f, 1.0f, 0.0f);
float radius = 2.5f;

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

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    camera.ProcessKeyboard(window, deltaTime);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // GLAD and GLFW initialization
    std::cout << "Setting up window..." << std::endl;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Chapter 2", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW Window" << std::endl;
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
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    std::cout << "Vendor: " << glGetString(GL_VENDOR) << "\n";
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << "\n";

    int nrAttributes;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    std::cout << "Max Vertex Attributes Supported: " << nrAttributes << "\n";
    std::cout << "Current Path: " << std::filesystem::current_path() << "\n\n";

    std::cout << "Compiling shaders..." << std::endl;
    Shader lightingShader("shaders/ch2.vs", "shaders/object.fs");
    if (lightingShader.ID == 0) 
    {
        std::cout << "CRITICAL ERROR: LightingShader failed to compile or link!\n";
        glfwTerminate();
        return -1;
    }

    Shader lightCubeShader("shaders/ch2.vs", "shaders/lighting.fs");
    if (lightCubeShader.ID == 0) 
    {
        std::cout << "CRITICAL ERROR: LightCubeShader failed to compile or link!\n";
        glfwTerminate();
        return -1;
    }

    unsigned int objectVAO, lightVAO, VBO;
    glGenVertexArrays(1, &objectVAO);
    glGenVertexArrays(1, &lightVAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(objectVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);

    // ===========================================================================
    camera.cameraPos = glm::vec3(-1.0f, 1.0f, 5.0f);
    std::cout << "Starting render loop..." << std::endl;
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        int screenWidth, screenHeight;
        glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
        if (!screenHeight) screenHeight = 1;
        float aspect = (float)screenWidth / (float)screenHeight;

        processInput(window);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 objectmodel = glm::mat4(1.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera.fov), aspect, 0.1f, 100.0f);
        glm::mat3 normalmatrix = glm::transpose(glm::inverse(glm::mat3(objectmodel)));

        float lightX = radius * cos(currentFrame / 2.0f);
        float lightZ = radius * sin(currentFrame / 2.0f);
        lightPos = glm::vec3(lightX, 1.0f, lightZ);
        glm::mat4 lightmodel = objectmodel;
        lightmodel = glm::translate(lightmodel, glm::vec3(lightPos));
        lightmodel = glm::scale(lightmodel, glm::vec3(0.2f));

        lightingShader.use();
        lightingShader.setVec3("material.ambient", glm::vec3(1.0f, 0.5f, 0.31f));
        lightingShader.setVec3("material.diffuse", glm::vec3(1.0f, 0.5f, 0.31f));
        lightingShader.setVec3("material.specular", glm::vec3(0.5f, 0.5f, 0.5f));
        lightingShader.setFloat("material.shininess", 32.0f);
        lightingShader.setVec3("light.lightPos", lightPos);
        lightingShader.setVec3("light.ambient", glm::vec3(0.2f));
        lightingShader.setVec3("light.diffuse", glm::vec3(0.5f));
        lightingShader.setVec3("light.specular", glm::vec3(1.0f));
        lightingShader.setVec3("viewPos", camera.cameraPos);
        lightingShader.setMat4("model", objectmodel);
        lightingShader.setMat4("view", view);
        lightingShader.setMat4("projection", projection);
        lightingShader.setMat3("normalmatrix", normalmatrix);
        glBindVertexArray(objectVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);

        lightCubeShader.use();
        lightCubeShader.setMat4("model", lightmodel);
        lightCubeShader.setMat4("view", view);
        lightCubeShader.setMat4("projection", projection);
        glBindVertexArray(lightVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}