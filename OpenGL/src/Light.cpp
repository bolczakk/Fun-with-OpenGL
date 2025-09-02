#include "Light.h"

const void PointLight::render(Shader shader) const {
	shader.setVec3("pointlight.position", position);

	shader.setFloat("pointlight.k0", k0);
	shader.setFloat("pointlight.k1", k1);
	shader.setFloat("pointlight.k2", k2);

	shader.setVec3("pointlight.ambient", ambient);
	shader.setVec3("pointlight.diffuse", diffuse);
	shader.setVec3("pointlight.specular", specular);
}

const void SpotLight::render(Shader shader) const {
	shader.setVec3("light.position", position);
	shader.setVec3("light.direction", direction);

	shader.setFloat("light.k0", k0);
	shader.setFloat("light.k1", k1);
	shader.setFloat("light.k2", k2);

	shader.setFloat("light.cutOff", cutOff);
	shader.setFloat("light.outerCutOff", outerCutOff);

	shader.setVec3("light.ambient", ambient);
	shader.setVec3("light.diffuse", diffuse);
	shader.setVec3("light.specular", specular);

	shader.setInt("light.lightOn", lightOn);
}

const void DirLight::render(Shader shader) const {
	shader.setVec3("dirlight.direction", direction);
	shader.setVec3("dirlight.ambient", ambient);
	shader.setVec3("dirlight.diffuse", diffuse);
	shader.setVec3("dirlight.specular", specular);
}
