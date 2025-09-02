#ifndef CROSS_H
#define CROSS_H

#include <glad/glad.h> 

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>
#include <vector>

#include "../Shader.h"

struct VertexCross {
	glm::vec3 Position;
	static std::vector<VertexCross> genList(double* vertices, int noVertices);
};

class Cross {
public:
    Cross(glm::vec3 size = glm::vec3(1.0f));
	const void Draw(Shader& shader) const;
	const void cleanup() const;

private:
	void setupMesh();
	void setupModel();
	glm::vec3 size;

	glm::mat4 modelUp;
	glm::mat4 modelRight;
	glm::mat4 modelLeft;
	glm::mat4 modelDown;

	float aspect = 1280.0f / 720.0f;
	glm::mat4 projection = glm::ortho(-1.0f * aspect, 1.0f * aspect, -1.0f, 1.0f, -1.0f, 1.0f);

	std::vector<VertexCross> vertices;

	unsigned int VAO;
	unsigned int VBO;
};

#endif