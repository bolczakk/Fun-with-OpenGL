#ifndef LAMP_HPP
#define LAMP_HPP

#include "Cube.hpp"
#include "../Light.h"

class Lamp : public Cube {
public:
	glm::vec3 lightColor;
	PointLight pointLight;
	Lamp(glm::vec3 lightColor, Material mat, float k0, float k1, float k2, glm::vec3 pos, glm::vec3 size)
		: lightColor(lightColor), pointLight({ pos, k0, k1, k2, mat.ambient, mat.diffuse, mat.specular }), Cube(pos, size) {
		init();
	}

	void render(Shader shader) {
		shader.setVec3("lightColor", lightColor);
		Cube::Draw(shader);
	}
};

#endif // !LAMP_HPP
