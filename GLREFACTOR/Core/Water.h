#pragma once
#include "AssetManager.h" 
#include "BackEnd.h" 
#include "../include/GLFW/glfw3.h" 
#include <glm.hpp>
#include <iostream>

struct Ocean {
	glm::vec3 position = glm::vec3(0);
	Plane surface;

    void Render() {
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), position);

        glBindVertexArray(surface.buffers.VAO);
        ShaderManager::g_Shaders.OceanWave.updateMat4("model", modelMatrix);
        ShaderManager::g_Shaders.OceanWave.updateMat4("view", BackEnd::currentCam->getView());
        ShaderManager::g_Shaders.OceanWave.updateMat4("projection", BackEnd::currentCam->getProj());
        ShaderManager::g_Shaders.OceanWave.updateFloat("time", glfwGetTime());
        glDrawElements(GL_TRIANGLES, surface.indices.size(), GL_UNSIGNED_INT, 0);
    }
};

struct GerstnerWave {
    glm::vec2 dir;   // normalized XZ
    float k;         // wave number
    float A;         // amplitude
    float omega;     // angular frequency
    float phase;     // phi
    float Q;         // steepness (0..1)
};

namespace Water {
	extern float SurfacePointAt(glm::vec3 location);
    extern glm::vec3 SurfaceNormalAt(const glm::vec3& position);

}