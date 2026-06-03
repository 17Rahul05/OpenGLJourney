#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <string>
#include <vector>

#include "Shader.h"

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture {
    unsigned int id;
    std::string type;
    std::string path;
};

class Mesh {
    public:
        // mesh data
        // ---------
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        // default constructor
        // -------------------
        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
        ~Mesh();

        // draw mesh
        // ----------------------
        void Draw(Shader &shader);

    private:
        // render date
        // -----------
        unsigned int VAO = 0;
        unsigned int VBO = 0;
        unsigned int EBO = 0;

        // initialize buffer in the setup function
        // ---------------------------------------
        void setupMesh();
};
