#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>


#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Material.h"

#include "io/Keyboard.h"

#include "models/Cube.hpp"
#include "models/Arrow.hpp"
#include "models/Cross.h"
#include "models/Lamp.hpp"


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
//void generate(unsigned int* VBO, unsigned int* VAO, unsigned int* EBO);

float vertices[] = {
    //y-axis
    -0.1f, -0.5f, 0.0f,
     0.1f, -0.5f, 0.0f, 
     0.1f,  0.5f, 0.0f,
     0.1f,  0.5f, 0.0f,
    -0.1f,  0.5f, 0.0f,
    -0.1f, -0.5f, 0.0f,   
    //triangle
    -0.3f, 0.5f, 0.0f,
    0.3f, 0.5f, 0.0f,
    0.0f, 1.0f, 0.0f,

    //x-axis
    -0.5f, -0.1f, 0.0f,
     0.5f, -0.1f, 0.0f,
     0.5f,  0.1f, 0.0f,
     0.5f,  0.1f, 0.0f,
    -0.5f,  0.1f, 0.0f,
    -0.5f, -0.1f, 0.0f,
    //triangle
    0.5f, 0.3f, 0.0f,
    0.5f, -0.3f, 0.0f,
    1.0f, 0.0f, 0.0f,

    //z-axis
     -0.1f, 0.0f, -0.5f,
     -0.1f, 0.0f, 0.5f,
     0.1f,  0.0f, 0.5f,
     0.1f,  0.0f, 0.5f,
     0.1f,  0.0f, -0.5f,
     -0.1f, -0.0f, -0.5f,
    //triangle
    -0.3f, 0.0f, 0.5f,
    0.3f, 0.0f, 0.5f,
    0.0f, 0.0f, 1.0f,
};

const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
bool spotLightOn = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "3D models watching", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, Keyboard::keyCallback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //stbi_set_flip_vertically_on_load(true);

    glEnable(GL_DEPTH_TEST);
    
    float groundVertices[] = {
        -50.0f, -10.0f, -50.0f,
         50.0f, -10.0f, -50.0f,
        -50.0f, -10.0f,  50.0f,
         50.0f, -10.0f,  50.0f 
    };

    unsigned int groundIndices[] = {
        0, 1, 2,
        1, 3, 2
    };


    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(groundVertices), groundVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(groundIndices), groundIndices, GL_STATIC_DRAW);

    // Pozycje wierzcho³ków
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);


    double prevTime = 0.0;
    double currentTime = 0.0;
    double timeDiff = 0.0;
    unsigned int counter = 0;

    Shader ourShader("assets/shaders/object.vs", "assets/shaders/object.fs");
    Shader lightShader("assets/shaders/object.vs", "assets/shaders/light.fs");
    Shader arrowShader("assets/shaders/object.vs", "assets/shaders/arrow.fs");
    Shader crossShader("assets/shaders/cross.vs", "assets/shaders/cross.fs");

    Model ourModel("assets/models/pumpkin/scene.gltf", glm::vec3(0.0f, 0.0f, -5.0f), glm::vec3(0.1f));

    Cube cube(Material::cyan_plastic, glm::vec3(0.0f, 0.0f, -3.0f), glm::vec3(0.5f));
    cube.init();

    Arrow arrow;

    Cross cross(glm::vec3(0.01f));

    Lamp lamp(glm::vec3(1.0f),
        Material::light,
        1.0f, 0.07f, 0.032f,
        glm::vec3(0.0, 2.0f, -12.0f), 
        glm::vec3(0.25f));

    SpotLight s = {
        camera.Position,
        camera.Front,
        glm::cos(glm::radians(6.0f)),
        glm::cos(glm::radians(10.0f)),
        1.0f, 0.07f, 0.032f,
        glm::vec3(0.1f),
        glm::vec3(0.8f),
        glm::vec3(0.9f),
        spotLightOn
    };

    DirLight dirLight = { 
        glm::vec3(-0.0f, -0.3f, -0.3f), 
        glm::vec3(0.5f, 0.5f, 0.5f), 
        glm::vec3(0.8f, 0.8f, 0.8f), 
        glm::vec3(0.6f, 0.6f, 0.6f)
    }; 

    while (!glfwWindowShouldClose(window)) {
        currentTime = glfwGetTime();
        timeDiff = currentTime - prevTime;
        counter++;
        if (timeDiff >= 1.0 / 30.0) {
            std::string FPS = std::to_string((1.0 / timeDiff) * counter);
            std::string newTitle = "3D models watching " + FPS + " FPS";
            glfwSetWindowTitle(window, newTitle.c_str());
            prevTime = currentTime;
            counter = 0;
        }
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);
        glClearColor(0.1, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();

        ourShader.use();

        glBindVertexArray(VAO);
        ourShader.setVec3("material.ambient", Material::chrome.ambient);
        ourShader.setVec3("material.diffuse", Material::chrome.diffuse);
        ourShader.setVec3("material.specular", Material::chrome.specular);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        s.position = camera.Position;
        s.direction = camera.Front;
        s.lightOn = spotLightOn;
        s.render(ourShader);

        ourShader.setVec3("viewPos", camera.Position);
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        ourModel.Draw(ourShader);
        cube.Draw(ourShader);

        dirLight.render(ourShader);

        lamp.pointLight.render(ourShader);

        //draw lamp
        lightShader.use();
        lightShader.setMat4("view", view);
        lightShader.setMat4("projection", projection);
        lamp.render(lightShader);

        //arrow
        arrowShader.use();
        arrowShader.setMat4("view", view);
        arrowShader.setMat4("projection", projection);
        arrow.render(arrowShader);

        glDepthFunc(GL_ALWAYS);

        crossShader.use();
        cross.Draw(crossShader);

        glDepthFunc(GL_LESS);

        if (camera.Position.y < -1.0f) {
            camera.Position.y += (- 1.0f-camera.Position.y)* 10.0f * timeDiff ;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    ourModel.cleanup();
    lamp.cleanup();
    arrow.cleanup();
    cube.cleanup();
    cross.cleanup();

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.ProcessKeyboard(UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWN, deltaTime);
    if (Keyboard::keyWentDown(GLFW_KEY_F))
        spotLightOn = !spotLightOn;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

//void generate(unsigned int* VBO, unsigned int* VAO, unsigned int* EBO) {
//    glGenVertexArrays(1, VAO);
//    glGenBuffers(1, VBO);
//    //glGenBuffers(1, EBO);
//
//    glBindVertexArray(*VAO);
//
//    glBindBuffer(GL_ARRAY_BUFFER, *VBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
//
//    /*glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO);
//    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);*/
//
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//}
