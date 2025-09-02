#include "Cross.h"

Cross::Cross(glm::vec3 size) : size(size), modelUp(glm::mat4(1.0f)), modelRight(glm::mat4(1.0f)), modelLeft(glm::mat4(1.0f)), modelDown(glm::mat4(1.0f)) {
	double vertices[] = {
		0.0f, 0.6667f * sqrt(3), 0.0f,
		-1.0f, -0.3333f * sqrt(3), 0.0f,
		1.0f, -0.3333f * sqrt(3), 0.0f 
	};
	setupModel();
	this->vertices = VertexCross::genList(vertices, 3);
	setupMesh();
}

void Cross::setupMesh() {
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(VertexCross), &vertices[0], GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexCross), (void*)0);

	glBindVertexArray(0);
}

void Cross::setupModel() {
	this->modelUp = glm::translate(this->modelUp, glm::vec3(0.0f, 0.02f, 0.0f));
	this->modelRight = glm::translate(this->modelRight, glm::vec3(0.02f, 0.0f, 0.0f));
	this->modelLeft = glm::translate(this->modelLeft, glm::vec3(-0.02f, -0.0f, 0.0f));
	this->modelDown = glm::translate(this->modelDown, glm::vec3(0.0f, -0.02f, 0.0f));

	this->modelUp = glm::scale(this->modelUp, size);
	this->modelRight = glm::scale(this->modelRight, size);
	this->modelLeft = glm::scale(this->modelLeft, size);
	this->modelDown = glm::scale(this->modelDown, size);

	this->modelRight = glm::rotate(modelRight, glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	this->modelLeft = glm::rotate(modelLeft, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	this->modelDown = glm::rotate(modelDown, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
}

const void Cross::cleanup() const {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

const void Cross::Draw(Shader& shader) const {
	shader.setMat4("projection", projection);
	shader.setMat4("model", modelUp);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

	shader.setMat4("model", modelRight);
	glDrawArrays(GL_TRIANGLES, 0, 3);

	shader.setMat4("model", modelLeft);
	glDrawArrays(GL_TRIANGLES, 0, 3);

	shader.setMat4("model", modelDown);
	glDrawArrays(GL_TRIANGLES, 0, 3);
}

std::vector<VertexCross> VertexCross::genList(double* vertices, int noVertices) {
	std::vector<VertexCross> ret(noVertices);
	int stride = sizeof(VertexCross) / sizeof(float);
	for (int i = 0; i < noVertices; i++) {
		ret[i].Position = glm::vec3(vertices[i * stride + 0], vertices[i * stride + 1], vertices[i * stride + 2]);
	}
	return ret;
}
