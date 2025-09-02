#ifndef ARROW_HPP
#define ARROW_HPP

#include "../Model.h"
#include "../Mesh.h"

class Arrow : public Model {
public:
    glm::vec3 color = glm::vec3(1.0f, 0.0f, 0.0f);
    Arrow(glm::vec3 pos = glm::vec3(0.0f), glm::vec3 size = glm::vec3(1.0f)) : Model(pos, size) {
        init();
    }
    void init() {
        unsigned int noVertices = 9;
        float vertices[] = {
            //z-axis
            -0.1f, 0.0f, -0.5f,     0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            -0.1f, 0.0f, 0.5f,      0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            0.1f,  0.0f, 0.5f,      0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            0.1f,  0.0f, 0.5f,      0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            0.1f,  0.0f, -0.5f,        0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            -0.1f, -0.0f, -0.5f,        0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            //triangle
            -0.3f, 0.0f, 0.5f,      0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            0.3f, 0.0f, 0.5f,       0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
            0.0f, 0.0f, 1.0f,       0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
        };
        std::vector<unsigned int> indices(noVertices);
        for (unsigned int i = 0; i < noVertices; i++) {
            indices[i] = i;
        }

        meshes.push_back(Mesh(Vertex::genList(vertices, noVertices), indices));
    }
    void render(Shader& shader) {
        shader.setVec3("color", color);
        Model::Draw(shader);
    }
};

#endif