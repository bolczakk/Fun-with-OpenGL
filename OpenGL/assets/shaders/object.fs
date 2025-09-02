#version 330 core

uniform sampler2D diffuse0;
uniform sampler2D specular0;
uniform int noTex;

struct Material {
    vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

struct Light {
    vec3 position;  
    vec3 direction;
    float cutOff;
    float outerCutOff;

    float k0;
    float k1;
    float k2;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    bool lightOn;
};

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float k0;
	float k1;
	float k2;
};

in vec3 FragPos;  
in vec3 Normal;  
in vec2 TexCoords;
  
uniform vec3 viewPos;

uniform Light light;
uniform DirLight dirlight;
uniform PointLight pointlight;

uniform Material material;

out vec4 FragColor;

vec3 calcSpotLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap);
vec3 calcPointLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap);
vec3 calcDirLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap);

void main()
{
    vec3 diffMap;
    vec3 specMap;
    if(noTex == 1){
		diffMap = material.diffuse;
		specMap = material.specular;
	}
	else{
		diffMap = texture(diffuse0, TexCoords).rgb;
		specMap = texture(specular0, TexCoords).rgb;
	}

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 norm = normalize(Normal);

    vec3 result;

    result = calcDirLight(norm, viewDir, diffMap, specMap);

    result += calcPointLight(norm, viewDir, diffMap, specMap);
        
    if(light.lightOn) {
        result += calcSpotLight(norm, viewDir, diffMap, specMap);
    }
    FragColor = vec4(result, 1.0);
}

vec3 calcSpotLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap) {
    vec3 lightDir = normalize(light.position - FragPos);

    vec3 ambient = light.ambient * diffMap;

    vec3 diffuse = vec3(0.0);
    float diff = max(dot(norm, lightDir), 0.0);
    diffuse = light.diffuse * diff * diffMap;  

    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = (light.cutOff - light.outerCutOff);
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    diffuse  *= intensity;

    vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess * 128);
	vec3 specular = light.specular * (spec * specMap);
    specular *= intensity;

    float dist = length(light.position - FragPos);
	float attenuation = 1.0 / (light.k0 + light.k1 * dist + light.k2 * (dist * dist));

    return (ambient + diffuse + specular) * attenuation;
}

vec3 calcPointLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap) {
    vec3 ambient = pointlight.ambient * diffMap;

    vec3 lightDir = normalize(pointlight.position - FragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = pointlight.diffuse * diff * diffMap;

    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess * 128);
    vec3 specular = pointlight.specular * (spec * specMap);

    float dist = length(pointlight.position - FragPos);
    float attenuation = 1.0 / (pointlight.k0 + pointlight.k1 * dist + pointlight.k2 * (dist * dist));

    return vec3(ambient + diffuse + specular) * attenuation;
}

vec3 calcDirLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap){
	vec3 ambient = dirlight.ambient * diffMap;
	vec3 lightDir = normalize(-dirlight.direction);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = dirlight.diffuse * (diff*diffMap);

	vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess * 128);
	vec3 specular = dirlight.specular * (spec * specMap);
	return vec3(ambient + diffuse + specular);
}