#pragma once
#include "Scene.h"
#include "Water.h"
#include <glm.hpp>
#include <iostream>

struct PhysicsBodyCube {
	PhysicsBodyCube(Object bodyModel, float massSet) : body(bodyModel) {
		position = bodyModel.position;
		rotation = bodyModel.rotation;
		mass = massSet;
		inverseMass = (mass > 0.0f) ? 1.0f / mass : 0.0f;

		if (mass == 1.0f) {
			glm::vec3 objectScale = bodyModel.scale;
			mass = objectScale.x * objectScale.y * objectScale.z;
		}

		// visual Debugger
		Scene::g_DebugDynamicCubes.emplace_back(DynamicRecPrism(position, glm::vec3(1)));
		debugIndex = Scene::g_DebugDynamicCubes.size() - 1;

		// update OBB
		glm::mat4 modelMatrix = GetModelMatrix();

		orientedBoundsBox.axes[0] = glm::normalize(glm::vec3(modelMatrix * glm::vec4(1, 0, 0, 0)));
		orientedBoundsBox.axes[1] = glm::normalize(glm::vec3(modelMatrix * glm::vec4(0, 1, 0, 0)));
		orientedBoundsBox.axes[2] = glm::normalize(glm::vec3(modelMatrix * glm::vec4(0, 0, 1, 0)));

		glm::vec3 meshHalf = 0.5f * (body.mesh.meshBoundingBox.max - body.mesh.meshBoundingBox.min);
		orientedBoundsBox.halfExtents = meshHalf * body.scale;
		orientedBoundsBox.position = position;

		updateRotation();

		glm::vec3 diag(
			(1.0f / 12.0f) * mass * (orientedBoundsBox.halfExtents.y * orientedBoundsBox.halfExtents.y + orientedBoundsBox.halfExtents.z * orientedBoundsBox.halfExtents.z),
			(1.0f / 12.0f) * mass * (orientedBoundsBox.halfExtents.x * orientedBoundsBox.halfExtents.x + orientedBoundsBox.halfExtents.z * orientedBoundsBox.halfExtents.z),
			(1.0f / 12.0f) * mass * (orientedBoundsBox.halfExtents.x * orientedBoundsBox.halfExtents.x + orientedBoundsBox.halfExtents.y * orientedBoundsBox.halfExtents.y)
		);

		invInertiaWorld = glm::mat3(0.0f);

		invInertiaLocal = glm::mat3(
			1/diag.x, 0.0f, 0.0f,
			0.0f, 1/diag.y, 0.0f,
			0.0f, 0.0f, 1/diag.z
			);

	}

	void CalculateAABB() {
		// get OBB half extents in local space
		glm::vec3 he = orientedBoundsBox.halfExtents;

		// build rotation matrix from quaternion
		glm::mat3 rot = glm::mat3_cast(rotation);

		// world half-extents: project rotated axes
		glm::vec3 worldHE =
			glm::abs(orientedBoundsBox.axes[0]) * he.x +
			glm::abs(orientedBoundsBox.axes[1]) * he.y +
			glm::abs(orientedBoundsBox.axes[2]) * he.z;

		updatedBoundsBox.min = position - worldHE;
		updatedBoundsBox.max = position + worldHE;
	}
	
	void moveObject(glm::vec3 direction) {
		position += direction;
		orientedBoundsBox.position = position;

		body.model = GetModelMatrix();
		Scene::g_DebugDynamicCubes[debugIndex].updateFromOBB(orientedBoundsBox);

		CalculateAABB();
	}

	void IntegrateRotation(float dt) {
		float w = glm::length(angularVelocity);

		if (w < 1e-6f) return;

		glm::quat deltaRot = glm::angleAxis(w * dt, glm::normalize(angularVelocity));
		rotation = glm::normalize(deltaRot * rotation);

		updateRotation();
	}

	void ApplyForceAtPoint(const glm::vec3& F, const glm::vec3& worldPoint) {
		// linear
		velocity += (F * inverseMass) * BackEnd::deltaTime;

		// angular
		glm::vec3 r = worldPoint - position;
		angularVelocity += (invInertiaWorld * glm::cross(r, F)) * BackEnd::deltaTime;
		//angularVelocity *= 0.98f; damping only if needed
	};

	void rotateObject(const glm::vec3& q) {
		glm::quat qx = glm::angleAxis(glm::radians(q.x), glm::vec3(1, 0, 0));
		glm::quat qy = glm::angleAxis(glm::radians(q.y), glm::vec3(0, 1, 0));
		glm::quat qz = glm::angleAxis(glm::radians(q.z), glm::vec3(0, 0, 1));
		
		glm::quat delta = glm::normalize(qz * qy * qx);

		rotation = glm::normalize(rotation * delta);

		updateRotation();
	}  
	
	void SetRotation(const glm::vec3& q) {
		glm::quat qx = glm::angleAxis(glm::radians(q.x), glm::vec3(1, 0, 0));
		glm::quat qy = glm::angleAxis(glm::radians(q.y), glm::vec3(0, 1, 0));
		glm::quat qz = glm::angleAxis(glm::radians(q.z), glm::vec3(0, 0, 1));
		rotation = glm::normalize(qz * qy * qx);

		updateRotation(); 
	}

	void updateRotation() {
		body.model = GetModelMatrix();
		orientedBoundsBox.position = position;
		rotation = glm::normalize(rotation);
		orientedBoundsBox.axes[0] = glm::normalize(rotation * glm::vec3(1, 0, 0));
		orientedBoundsBox.axes[1] = glm::normalize(rotation * glm::vec3(0, 1, 0));
		orientedBoundsBox.axes[2] = glm::normalize(rotation * glm::vec3(0, 0, 1));
		invInertiaWorld = glm::mat3_cast(rotation) * invInertiaLocal * glm::transpose(glm::mat3_cast(rotation));
		CalculateAABB();
		Scene::g_DebugDynamicCubes[debugIndex].updateFromOBB(orientedBoundsBox);
	}

	glm::mat4 GetModelMatrix() const {
		glm::mat4 T = glm::translate(glm::mat4(1.0f), position);
		glm::mat4 R = glm::mat4_cast(rotation);
		glm::mat4 S = glm::scale(glm::mat4(1.0f), body.scale);
		return T * R * S;
	}

	std::vector<glm::vec3> GetCorners() {
		std::vector<glm::vec3> corners;
		corners.reserve(8);

		glm::vec3 hx = orientedBoundsBox.axes[0] * orientedBoundsBox.halfExtents.x;
		glm::vec3 hy = orientedBoundsBox.axes[1] * orientedBoundsBox.halfExtents.y;
		glm::vec3 hz = orientedBoundsBox.axes[2] * orientedBoundsBox.halfExtents.z;

		for (int xi = -1; xi <= 1; xi += 2) {
			for (int yi = -1; yi <= 1; yi += 2) {
				for (int zi = -1; zi <= 1; zi += 2) {
					glm::vec3 corner = orientedBoundsBox.position + float(xi) * hx + float(yi) * hy + float(zi) * hz;
					corners.push_back(corner);
				}
			}
		}

		return corners;
	}

	AABB updatedBoundsBox;
	OBB orientedBoundsBox;
	int debugIndex = -1;
	int ID = 0;
	Object body;

	float mass = 1.0f;
	float inverseMass = 1.0f / mass;
	float restitution = 0; // bounciness, between 0 and 1

	bool isColliding = false;
	bool gravityOn = true;

	glm::vec3 position = glm::vec3(0);
	glm::vec3 velocity = glm::vec3(0);
	glm::quat rotation = glm::quat(glm::vec3(0));
	glm::vec3 angularVelocity = glm::vec3(0.0f);	 // worldspace axis * magnitude = radians/sec

	glm::mat3 invInertiaLocal;
	glm::mat3 invInertiaWorld;
};

struct Boat {
	PhysicsBodyCube& Body;

	Boat(PhysicsBodyCube& body)
		: Body(body)
	{}
};

namespace Physics { 
	extern std::vector<PhysicsBodyCube> g_RigidCubes;
	extern std::vector<Boat> g_Boat;

	struct Contact;

	void Init();
	void Update();
	void UpdateRigidBodies();
	bool AABBCheck(AABB a, AABB b);
	Contact OBBCheck(OBB a, OBB b);
	void projectOBB(const OBB& obb, const glm::vec3& axis, float& min, float& max);
	bool overlapsOnAxis(Contact& colInf, const OBB& a, const OBB& b, const glm::vec3& axis, bool updateNormal);
	std::vector<glm::vec3> GetFaceVertices(const glm::vec3& center,
		const glm::vec3 axes[3],
		const glm::vec3& halfExtents,
		const glm::vec3& faceNormal);
	std::vector<glm::vec3> ClipPolygon(const std::vector<glm::vec3>& poly,
		const glm::vec3& planeNormal,
		float planeOffset);
	std::vector<Contact> GenerateContacts(PhysicsBodyCube& A,
		PhysicsBodyCube& B,
		const Contact& satInfo);
	void AccumulateVelocity(Contact& info, PhysicsBodyCube& a, PhysicsBodyCube& b);
	void PositionalCorrection(Contact& info, PhysicsBodyCube& a, PhysicsBodyCube& b);
}
