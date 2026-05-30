#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

class Camera {
public:
    glm::vec3 cameraPos;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;

    float yaw;
    float pitch;
    float fov;

    Camera() : 
        cameraPos(0.0f, 10.0f, 0.0f),
        cameraFront(0.0f, -0.8f, -0.6f),
        cameraUp(0.0f, 1.0f, 0.0f),
        yaw(-90.0f), pitch(0.0f), fov(40.0f) {}

    glm::mat4 GetViewMatrix() const {
        return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
    }

    void ProcessKeyboard(GLFWwindow *window, float deltaTime) {
        float cameraSpeed = 3.5f * deltaTime;
        glm::vec3 fpsfront = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ? cameraFront : glm::normalize(glm::vec3(cameraFront.x, 0.0f, cameraFront.z)));

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            cameraPos += cameraSpeed * fpsfront;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            cameraPos -= cameraSpeed * fpsfront;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }

    void ProcessMouseMovement(float xoffset, float yoffset) {
        float sensitivity = 0.05f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        yaw += xoffset;
        pitch = std::clamp(pitch + yoffset, -89.0f, 89.0f);

        glm::vec3 direction;
        direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        direction.y = sin(glm::radians(pitch));
        direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        cameraFront = glm::normalize(direction);
    }

    void ProcessMouseScroll(float yoffset) {
        fov = std::clamp(fov - yoffset, 1.0f, 45.0f);
    }
};

#endif
