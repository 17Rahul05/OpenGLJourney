#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Camera.h"
#include "Model.h"
#include "Lighting.h"
#include <iostream>
#include <filesystem>

// Force NVIDIA Optimus to use the high-performance RTX 4060                                                              
extern "C" {                                                                                                              
    __declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;                                                 
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1; // Does the same for AMD GPUs                     
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 900;

// camera
Camera camera;
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

// Flashlight
bool rightMousePressed = false;
LightingSettings lightsettings;

// UI State
bool uiMode = false;
bool tabKeyPressed = false;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    std::cout << "Setting up window..." << std::endl;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL - Chapter 3", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    // glfwSwapInterval(0); // Vsync: 0->disabled, 1->enabled
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse initially
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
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

    // build shader program
    // --------------------
    std::cout << "Compiling shaders..." << std::endl;
    Shader modelShader("shaders/model_loading.vs", "shaders/object.fs");
    if (modelShader.ID == 0) 
    {
        std::cout << "CRITICAL ERROR: modelShader failed to compile or link!\n";
        glfwTerminate();
        return -1;
    }

    // loading model
    // -------------
    Model Bag("models/backpack/backpack.obj");

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // Setup Dear ImGui context
    // ------------------------
    float highDPIScaleFactor = 2.0f;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // scale ImGui context
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(highDPIScaleFactor);
    io.Fonts->AddFontFromFileTTF("external/imgui/misc/fonts/JetBrainsMono-Regular.ttf", 16.0f * highDPIScaleFactor);

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    std::cout << "Starting render loop..." << std::endl;
    glm::vec4 CLR(0.1f, 0.1f, 0.1f, 1.0f);

    // --------------

    // render loop
    // -----------
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    modelShader.use();
    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(CLR.x, CLR.y, CLR.z, CLR.w);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        int screenWidth, screenHeight;
        glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
        if (!screenHeight) screenHeight = 1; // Prevent division by zero
        float aspect = (float)screenWidth / (float)screenHeight;

        // pass projection matrix to shader (note that in this case it could change every frame)
        glm::mat4 projection = glm::perspective(glm::radians(camera.fov), aspect, 0.1f, 100.0f);
        
        // camera/view transformation
        glm::mat4 view = camera.GetViewMatrix();

        // model transformation
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));                                     
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));         

        modelShader.setMat4("view", view);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("model", model);
        lightsettings.renderLight(modelShader, camera);

        Bag.Draw(modelShader);

        if (uiMode) {
            ImGui::Begin("Settings");
            ImGui::Text("UI Mode is Active");
            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
            ImGui::ColorEdit4("Background", glm::value_ptr(CLR));
            lightsettings.drawUI();
            ImGui::End();
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Spotlight Toggle
    // SpotLight Toggle
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        if (!rightMousePressed) {
            lightsettings.isSpotLightOn = !lightsettings.isSpotLightOn;
            rightMousePressed = true;
        }
    }
    else rightMousePressed = false;

    // Tab key toggle logic
    bool currentTabState = glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS;
    if (currentTabState && !tabKeyPressed)
    {
        uiMode = !uiMode;
        if (uiMode)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
        else
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            firstMouse = true; // prevent camera jump when switching back
        }
    }
    tabKeyPressed = currentTabState;

    if (!uiMode) {
        camera.ProcessKeyboard(window, deltaTime);
    }
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    if (uiMode) return;

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    if (uiMode) return;
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}
