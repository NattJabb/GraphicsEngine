#include "Water.h"

namespace Water {
	std::vector<GerstnerWave> WaveList;
	
	float SurfacePointAt(glm::vec3 location) {
		return glm::sin(location.x + glfwGetTime()) / 2;
	};

    glm::vec3 SurfaceNormalAt(const glm::vec3& position) {
        float epsilon = 0.1f; // small offset for sampling

        // sample 4 points around the position
        float center = SurfacePointAt(position);
        float right = SurfacePointAt(position + glm::vec3(epsilon, 0, 0));
        float left = SurfacePointAt(position - glm::vec3(epsilon, 0, 0));
        float forward = SurfacePointAt(position + glm::vec3(0, 0, epsilon));
        float back = SurfacePointAt(position - glm::vec3(0, 0, epsilon));

        // calculate gradients (slope)
        float dx = (right - left) / (2.0f * epsilon);
        float dz = (forward - back) / (2.0f * epsilon);

        // normal vector = (-dx, 1, -dz) normalized
        glm::vec3 normal(-dx, 1.0f, -dz);
        return glm::normalize(normal);
    }
}