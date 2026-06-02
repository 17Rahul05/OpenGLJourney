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
#include "TextureHelper.h"

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

Camera camera;
float lastX = SCR_WIDTH  / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

bool firstMouse = true;
bool isSpotLightOn = true;
bool rightMousePressed = false;

// Light Source Position
// glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
// float radius = 2.5f;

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
    
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        if (!rightMousePressed) {
            isSpotLightOn = !isSpotLightOn;
            rightMousePressed = true;
        }
    }
    else rightMousePressed = false;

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
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    std::cout << "Setting up diffuse and specular maps..." << std::endl;
    unsigned int diffuseMap, specularMap;
    diffuseMap = loadTexture("textures/container2.png");
    specularMap = loadTexture("textures/container2_specular.png");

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

        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera.fov), aspect, 0.1f, 100.0f);

        glm::vec3 lightColor = glm::vec3(1.0f);
        glm::vec3 diffuseColor = lightColor * glm::vec3(0.5f);
        glm::vec3 ambientColor = diffuseColor * glm::vec3(0.2f);

        
        lightingShader.use();
        lightingShader.setInt("material.diffuse", 0);
        lightingShader.setInt("material.specular", 1);
        lightingShader.setFloat("material.shininess", 32.0f);

        lightingShader.setVec3("dirLight.direction", glm::vec3(-0.2f, -1.0f, -0.3f));
        lightingShader.setVec3("dirLight.ambient", ambientColor);
        lightingShader.setVec3("dirLight.diffuse", diffuseColor);
        lightingShader.setVec3("dirLight.specular", lightColor);

        for (int i = 0; i < 4; i++) {
            std::string number = std::to_string(i);
            std::string prefix = "pointLights[" + number + "].";
            lightingShader.setVec3(prefix + "position", pointLightPositions[i]);
            lightingShader.setVec3(prefix + "ambient", ambientColor / 2.0f);
            lightingShader.setVec3(prefix + "diffuse", diffuseColor);
            lightingShader.setVec3(prefix + "specular", lightColor);
            lightingShader.setFloat(prefix + "constant", 1.0f);
            lightingShader.setFloat(prefix + "linear", 0.09f);
            lightingShader.setFloat(prefix + "quadratic", 0.032f);
        }

        lightingShader.setVec3("spotLight.position", camera.cameraPos);
        lightingShader.setVec3("spotLight.direction", camera.cameraFront);
        lightingShader.setVec3("spotLight.ambient", ambientColor);
        lightingShader.setVec3("spotLight.diffuse", diffuseColor + 0.3f);
        lightingShader.setVec3("spotLight.specular", lightColor);
        lightingShader.setFloat("spotLight.cutoff", glm::cos(glm::radians(12.5f)));
        lightingShader.setFloat("spotLight.outerCutoff", glm::cos(glm::radians(17.5f)));
        lightingShader.setFloat("spotLight.constant", 1.0f);
        lightingShader.setFloat("spotLight.linear", 0.045f);
        lightingShader.setFloat("spotLight.quadratic", 0.0075f);
        lightingShader.setBool("spotLight.isOn", isSpotLightOn);
        lightingShader.setVec3("viewPos", camera.cameraPos);

        lightingShader.setMat4("view", view);
        lightingShader.setMat4("projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);
        glBindVertexArray(objectVAO);
        for (int i = 0; i < 10; i++) {
            float angle = 20.0f * i;
            glm::mat4 objectmodel = glm::mat4(1.0f);
            objectmodel = glm::translate(objectmodel, cubePositions[i]);
            objectmodel = glm::rotate(objectmodel, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            glm::mat3 normalmatrix = glm::transpose(glm::inverse(glm::mat3(objectmodel)));
            lightingShader.setMat4("model", objectmodel);
            lightingShader.setMat3("normalmatrix", normalmatrix);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindVertexArray(0);
        
        
        lightCubeShader.use();
        lightCubeShader.setVec3("lightColor", lightColor);
        lightCubeShader.setMat4("view", view);
        lightCubeShader.setMat4("projection", projection);
        glBindVertexArray(lightVAO);
        for (int i = 0; i < 4; i++) {
            glm::mat4 lightmodel = glm::mat4(1.0f);
            lightmodel = glm::translate(lightmodel, pointLightPositions[i]);
            lightmodel = glm::scale(lightmodel, glm::vec3(0.2f));
            lightCubeShader.setMat4("model", lightmodel);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &objectVAO);
    glDeleteVertexArrays(1, &lightVAO);
    glDeleteBuffers(1, &VBO);
    glDeleteTextures(1, &diffuseMap);
    glDeleteTextures(1, &specularMap);

    glfwTerminate();
    return 0;
}