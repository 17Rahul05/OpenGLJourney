#pragma once

#include "imgui.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Camera.h"
#include "Vertices.h"

struct LightingSettings {
    // material and light properties (variables)
    // -----------------------------------------

    // Material Shininess
    float shininess = 32.0f;

    // Directional Light Variables
    glm::vec3 dirLightDir{-0.2f, -1.0f, -0.3f};
    glm::vec3 dirLightAmb{0.1f, 0.1f, 0.1f};
    glm::vec3 dirLightDiff{0.5f, 0.5f, 0.5f};
    glm::vec3 dirLightSpec{1.0f, 1.0f, 1.0f};

    // Point Light Variables
    int nr_point_lights{0};
    glm::vec3 pointLightAmb{0.05f, 0.05f, 0.05f};
    glm::vec3 pointLightDiff{0.8f, 0.8f, 0.8f};
    glm::vec3 pointLightSpec{1.0f, 1.0f, 1.0f};
    float pointLightLinear{0.09f};
    float pointLightQuad{0.032f};

    // Spot Light Variables
    glm::vec3 spotLightAmb{0.0f, 0.0f, 0.0f};
    glm::vec3 spotLightDiff{1.0f, 1.0f, 1.0f};
    glm::vec3 spotLightSpec{1.0f, 1.0f, 1.0f};
    float spotLightCutOff{12.5f};
    float spotLightOuterCutOff{17.5f};
    float spotLightCutOffCos{glm::cos(glm::radians(12.5f))};
    float spotLightOuterCutOffCos{glm::cos(glm::radians(17.5f))};
    float spotLightLinear{0.045f};
    float spotLightQuad{0.0075f};
    bool isSpotLightOn{false};

    void renderLight(Shader &shader, Camera &camera) {
        shader.use();
        shader.setFloat("material.shininess", shininess);

        shader.setVec3("dirLight.direction", dirLightDir);
        shader.setVec3("dirLight.ambient", dirLightAmb);
        shader.setVec3("dirLight.diffuse", dirLightDiff);
        shader.setVec3("dirLight.specular", dirLightSpec);

        for (int i = 0; i < nr_point_lights; i++) {
            std::string number = std::to_string(i);
            std::string prefix = "pointLights[" + number + "].";
            shader.setVec3(prefix + "position", pointLightPositions[i]);
            shader.setVec3(prefix + "ambient", pointLightAmb);
            shader.setVec3(prefix + "diffuse", pointLightDiff);
            shader.setVec3(prefix + "specular", pointLightSpec);
            shader.setFloat(prefix + "constant", 1.0f);
            shader.setFloat(prefix + "linear", pointLightLinear);
            shader.setFloat(prefix + "quadratic", pointLightQuad);
        }

        shader.setVec3("spotLight.position", camera.cameraPos);
        shader.setVec3("spotLight.direction", camera.cameraFront);
        shader.setVec3("spotLight.ambient", spotLightAmb);
        shader.setVec3("spotLight.diffuse", spotLightDiff);
        shader.setVec3("spotLight.specular", spotLightSpec);
        shader.setFloat("spotLight.cutoff", spotLightCutOffCos);
        shader.setFloat("spotLight.outerCutoff", spotLightOuterCutOffCos);
        shader.setFloat("spotLight.constant", 1.0f);
        shader.setFloat("spotLight.linear", spotLightLinear);
        shader.setFloat("spotLight.quadratic", spotLightQuad);
        shader.setBool("spotLight.isOn", isSpotLightOn);
        shader.setVec3("viewPos", camera.cameraPos);
    }

    void drawUI() {
        if (ImGui::CollapsingHeader("Directional Light")) {
            ImGui::SliderFloat3("Dir Direction", glm::value_ptr(dirLightDir), -1.0f, 1.0f);
            ImGui::ColorEdit3("Dir Ambient", glm::value_ptr(dirLightAmb));
            ImGui::ColorEdit3("Dir Diffuse", glm::value_ptr(dirLightDiff));
            ImGui::ColorEdit3("Dir Specular", glm::value_ptr(dirLightSpec));
        }

        if (ImGui::CollapsingHeader("Point Lights (Global)")) {
            ImGui::ColorEdit3("Point Ambient", glm::value_ptr(pointLightAmb));
            ImGui::ColorEdit3("Point Diffuse", glm::value_ptr(pointLightDiff));
            ImGui::ColorEdit3("Point Specular", glm::value_ptr(pointLightSpec));
            ImGui::SliderFloat("Point Linear", &pointLightLinear, 0.0014f, 0.7f, "%.4f");
            ImGui::SliderFloat("Point Quadratic", &pointLightQuad, 0.000007f, 1.8f, "%.6f");
        }

        if (ImGui::CollapsingHeader("SpotLight")) {
            ImGui::ColorEdit3("Spot Ambient", glm::value_ptr(spotLightAmb));
            ImGui::ColorEdit3("Spot Diffuse", glm::value_ptr(spotLightDiff));
            ImGui::ColorEdit3("Spot Specular", glm::value_ptr(spotLightSpec));
            if (ImGui::SliderFloat("Inner Cutoff", &spotLightCutOff, 2.0f, 45.0f, "%.1f deg")) {
                spotLightCutOffCos = glm::cos(glm::radians(spotLightCutOff));
            }
            if (ImGui::SliderFloat("Outer Cutoff", &spotLightOuterCutOff, 2.0f, 45.0f, "%.1f deg")) {
                spotLightOuterCutOffCos = glm::cos(glm::radians(spotLightOuterCutOff));
            }
            ImGui::SliderFloat("Spot Linear", &spotLightLinear, 0.0014f, 0.7f, "%.4f");
            ImGui::SliderFloat("Spot Quadratic", &spotLightQuad, 0.000007f, 1.8f, "%.6f");
        }
    }
};