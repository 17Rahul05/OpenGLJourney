#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <filesystem>
#include "Shader.h"
#include <stb_image.h>
#include <cmath>
#include <algorithm>

// GLM includes
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Function to process input
void processInput(GLFWwindow *window, float& alpha)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        alpha = std::min(1.0f, alpha + 0.0005f);

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        alpha = std::max(0.0f, alpha - 0.0005f);
}

// Function to handle window resizing
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    //  GLAD and GLFW initialization
    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Creating the window
    GLFWwindow *window = glfwCreateWindow(1200, 900, "Panel", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW Window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Load GLAD (Connexts us to the GPU Drivers)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    int nrAttributes;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    std::cout << "Max Vertex Attributes Supported: " << nrAttributes << std::endl;

    // ==================================================================

    std::cout << "Current Path: " << std::filesystem::current_path() << std::endl;
    std::cout << std::endl;

    // Initializing vertex data
    float vertices[] = {
        // positions          // colors           // texture coords
        -0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,   // bottom left
        -0.5f,  0.5f, 0.0f,   0.0f, 1.0f, 1.0f,   0.0f, 1.0f,    // top left
         0.5f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,    // top right
         0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f   // bottom right
    };

    unsigned int indices[] = {
        0, 1, 2,    // first triangle
        0, 2, 3     // second triangle 
    };

    // Create Shader Program
    std::cout << "DEBUG: Attempting to create shader..." << std::endl;
    Shader myshader("shaders/shader.vs", "shaders/shader.fs");

    if (myshader.ID == 0) {
        std::cout << "CRITICAL ERROR: Shader failed to compile ot link!" << std::endl;
        glfwTerminate();
        return -1;
    }

    std::cout << "DEBUG: Attempting to setup VAO/VBO..." << std::endl;
    // Creating Vertex Buffer Object (VBO)
    unsigned int VBO;
    glGenBuffers(1, &VBO);

    // Creating Element Buffer Object (EBO)
    unsigned int EBO;
    glGenBuffers(1, &EBO);

    // Creating Vertex Array Object (VAO)
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    // texture coord attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);

    // unbind VAO once attributes are set
    glBindVertexArray(0);

    // load and create a texture 
    // -------------------------
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // tell stb_image.h to flip loaded texture's on the y-axis.
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    unsigned int texture[2];
    glGenTextures(2, texture);
    glBindTexture(GL_TEXTURE_2D, texture[0]);
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load image, create texture and generate mipmaps
    unsigned char *data = stbi_load("container.jpg", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture0" << std::endl;
    }
    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, texture[1]);
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load image, create texture and generate mipmaps
    data = stbi_load("dp2.jpeg", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture1" << std::endl;
    }
    stbi_image_free(data);

    // For drawing in wireframe Mode
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // ==================================================================

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    //          Matrix Tran
    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    //trans = glm::scale(trans, glm::vec3(0.5f, 0.5f, 0.5f));


    // ==================================================================

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    //          Render Loop
    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    // The Render Loop (Keeping the window open)
    std::cout << "DEBUG: Entering Render Loop..." << std::endl;

    // setting shader and uniforms
    myshader.use();
    myshader.setInt("texture0", 0);
    myshader.setInt("texture1", 1);

    unsigned int modelLoc = glGetUniformLocation(myshader.ID, "model");
    unsigned int viewLoc = glGetUniformLocation(myshader.ID, "view");
    unsigned int projectionLoc = glGetUniformLocation(myshader.ID, "projection");

    float alpha = 0.0;

    while (!glfwWindowShouldClose(window))
    {
        // Input
        processInput(window, alpha);

        // Rendering Commands (Set background color)
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture[1]);

        // Drawing the triangle
        float timeValue = glfwGetTime();
        float scaleValue = sin(timeValue);
        myshader.setFloat("mixval", alpha);

        glBindVertexArray(VAO);

        // model matrix
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));

        // view matrix (moving backwards)
        glm::mat4 view = glm::mat4(1.0f); 
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

        // projection matrix
        glm::mat4 projection;
        projection = glm::perspective(glm::radians(45.0f), 1200.0f / 900.0f, 0.1f, 100.0f);

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
                
        glBindVertexArray(0);

        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}