#include "Physics.h"

namespace Physics {
	std::vector<PhysicsBodyCube> g_RigidCubes;
	std::vector<Boat> g_Boat;
	
	struct Contact {
		bool colliding = false;
		glm::vec3 point;       // Contact point
		glm::vec3 normal;      // Collision normal (points toward A)
		float depth;           // Penetration depth

		PhysicsBodyCube* bodyA;
		PhysicsBodyCube* bodyB;
	};

	std::vector<Contact> ContactManifold;

	void Init() {
		PhysicsBodyCube floor(Object(ObjPosData(glm::vec3(0, -30, 0), glm::vec3(0), glm::vec3(100, 1, 100)), "cube.obj", ShaderManager::g_Shaders.Basic), 0);
		g_RigidCubes.emplace_back(floor);
		
		PhysicsBodyCube secStatic(Object(ObjPosData(glm::vec3(0, -2, 0), glm::vec3(0), glm::vec3(10.0f, 1.0f, 10.0f)), "cube.obj", ShaderManager::g_Shaders.Basic), 0);
		g_RigidCubes.emplace_back(secStatic);

		PhysicsBodyCube firstRigid(Object(ObjPosData(glm::vec3(-3.0f, 0, 0), glm::vec3(0), glm::vec3(1)), "cube.obj", ShaderManager::g_Shaders.Basic), 1.0f);
		firstRigid.velocity = glm::vec3(0, 0, 0);
		firstRigid.SetRotation(glm::vec3(0));
		firstRigid.ID = 1;
		g_RigidCubes.emplace_back(firstRigid);	  
		
		PhysicsBodyCube secRigid(Object(ObjPosData(glm::vec3(0.25f, 2.5f, 0.0f), glm::vec3(0), glm::vec3(1, 0.5, 1)), "cube.obj", ShaderManager::g_Shaders.Basic), 1.0f);
		secRigid.velocity = glm::vec3(0, 0, 0);
		secRigid.SetRotation(glm::vec3(0, 0, -45));
		secRigid.ID = 2;
		g_RigidCubes.emplace_back(secRigid);
		
		PhysicsBodyCube thirdRigid(Object(ObjPosData(glm::vec3(2.85f, 1.15f, 0.0f), glm::vec3(0), glm::vec3(1)), "cube.obj", ShaderManager::g_Shaders.Basic), 1.0f);
		thirdRigid.velocity = glm::vec3(0, 0, 0);
		thirdRigid.SetRotation(glm::vec3(0, 0, 0));
		thirdRigid.ID = 3;
		g_RigidCubes.emplace_back(thirdRigid); 
		
		PhysicsBodyCube four(Object(ObjPosData(glm::vec3(5.85f, 1.15f, 0.0f), glm::vec3(0), glm::vec3(2, 1, 1)), "cube.obj", ShaderManager::g_Shaders.Basic), 1.0f);
		four.velocity = glm::vec3(0, 0, 0);
		four.SetRotation(glm::vec3(0, 0, 0));
		four.ID = 4;
		g_RigidCubes.emplace_back(four);


		PhysicsBodyCube boatBody(Object(ObjPosData(glm::vec3(3.2f, 0, 13.0f), glm::vec3(0), glm::vec3(2, 0.25f, 1)), "cube.obj", ShaderManager::g_Shaders.Basic), 1.0f);
		boatBody.velocity = glm::vec3(0);
		boatBody.SetRotation(glm::vec3(0));
		g_RigidCubes.emplace_back(boatBody);
		Boat newBoat(g_RigidCubes[6]);
		g_Boat.emplace_back(newBoat);
	};
									 
	void Update() {
		if (!BackEnd::PausePhysics) {
			UpdateRigidBodies();
		}
	};

	void UpdateRigidBodies() {
		//std::cout << "UpdateRigid UPDATE\n";
		
		// Reset states
		for (auto& cube : g_RigidCubes) {
			cube.isColliding = false;
		}

		for (auto& cube : g_RigidCubes) {
			if (cube.inverseMass == 0) continue;
			cube.velocity += cube.mass * glm::vec3(0, -9.8f, 0) * BackEnd::deltaTime;
			if (&cube == &g_RigidCubes[2]) {
				cube.velocity.x = 2.0f;
			}
		}

		for (Boat& boat : g_Boat) {
			glm::vec3 right(1, 0, 0);
			glm::mat3 R = glm::mat3_cast(boat.Body.rotation);
			glm::vec3 worldRight = R * right * 3.0f;


			//boat.Body.velocity += worldRight * BackEnd::deltaTime;
		}

		for (Boat& boat : g_Boat) {
			glm::vec3 HE = boat.Body.orientedBoundsBox.halfExtents;

			glm::vec3 FL(-HE.x, 0, -HE.z);
			glm::vec3 FR(HE.x,  0, -HE.z);
			glm::vec3 BL(-HE.x, 0, HE.z);
			glm::vec3 BR(HE.x,  0, HE.z);
			
			glm::vec3 ML(-HE.x, 0, 0);
			glm::vec3 MR(HE.x,  0, 0);
			glm::vec3 BM(0,  0, -HE.z);
			glm::vec3 FM(0,  0, HE.z);
			
			glm::mat3 R = glm::mat3_cast(boat.Body.rotation);

			std::vector<glm::vec3> Points;
			//glm::vec3 zero(0);
			//Points.emplace_back(zero);
			
			
			Points.emplace_back(FL);
			Points.emplace_back(FR);
			Points.emplace_back(BL);
			Points.emplace_back(BR);
			Points.emplace_back(ML);
			Points.emplace_back(MR);
			Points.emplace_back(BM);
			Points.emplace_back(FM);
			
			

			for (glm::vec3 Check : Points) {
				glm::vec3 worldOffset = boat.Body.position + R * Check;
				float waterSurfaceY = Water::SurfacePointAt(worldOffset);

				if (worldOffset.y < waterSurfaceY) {
					float depth = waterSurfaceY - worldOffset.y;
					
					glm::vec3 surfaceNormal = Water::SurfaceNormalAt(worldOffset);
					surfaceNormal = glm::vec3(0, 1, 0);

					glm::vec3 buoyancyForce = surfaceNormal * depth;

					glm::vec3 r = worldOffset - boat.Body.position;
					glm::vec3 pointVelocity = boat.Body.velocity + glm::cross(boat.Body.angularVelocity, r);
					glm::vec3 dragForce = -pointVelocity * 0.1f; // Drag coefficient

					boat.Body.ApplyForceAtPoint(buoyancyForce + dragForce, worldOffset);
				}
			}

			//std::cout << "Boat Velocity: ";
			//Util::printVec3(boat.Body.velocity);
			//std::cout << "\n\n";
		}

		ContactManifold.clear();

		for (size_t i = 0; i < g_RigidCubes.size(); i++) {
			for (size_t j = i + 1; j < g_RigidCubes.size(); j++) {
				PhysicsBodyCube& A = g_RigidCubes[i];
				PhysicsBodyCube& B = g_RigidCubes[j];

				if (AABBCheck(A.updatedBoundsBox, B.updatedBoundsBox)) {
					Contact info = OBBCheck(A.orientedBoundsBox, B.orientedBoundsBox);
					if (info.colliding) {
						info.bodyA = &A;
						info.bodyB = &B;
						auto contacts = GenerateContacts(A, B, info);
						for (auto& c : contacts) {
							ContactManifold.push_back(c);
						}
						A.isColliding = true;
						B.isColliding = true;
					}
				}
			}
		}

		// combine Similar contacts
		std::vector<Contact> CombinedContacts;
		std::vector<bool> beenCombined(ContactManifold.size(), false);

		for (int i = 0; i < ContactManifold.size(); i++) {
			if (beenCombined[i]) continue;

			Contact A = ContactManifold[i];
			Contact combinedContact = A;
			int ctr = 1;

			// group points for averaging
			std::vector<glm::vec3> points = { A.point };

			for (int j = i + 1; j < ContactManifold.size(); j++) {
				if (beenCombined[j]) continue;

				Contact B = ContactManifold[j];

				// only combine if EXACT same body pair in SAME order
				if (A.bodyA == B.bodyA && A.bodyB == B.bodyB) {
					float normalSimilarity = glm::dot(A.normal, B.normal);
					float distance = glm::length(A.point - B.point);

					if (normalSimilarity > 0.99f && distance <= 0.2f) {
						ctr++;
						beenCombined[j] = true;
						combinedContact.depth = std::max(combinedContact.depth, B.depth);
						points.push_back(B.point);
					}
				}
			}

			// calculate centroid of all points
			glm::vec3 centroid(0.0f);
			for (const auto& p : points) {
				centroid += p;
			}
			combinedContact.point = centroid / static_cast<float>(points.size());

			CombinedContacts.push_back(combinedContact);
		}

		ContactManifold = CombinedContacts;

		for (Contact& c : ContactManifold) {
			if (c.bodyA->inverseMass != 0 && c.bodyB->inverseMass != 0) {
				// check if contact point is actually between the objects
				glm::vec3 toA = glm::normalize(c.bodyA->position - c.point);
				glm::vec3 toB = glm::normalize(c.bodyB->position - c.point);
				float dotA = glm::dot(toA, c.normal);
				float dotB = glm::dot(toB, -c.normal);
			}
		}

		int solverIterations = 8;
		for (int iter = 0; iter < solverIterations; ++iter) {
			for (Contact& contact : ContactManifold) {
				AccumulateVelocity(contact, *contact.bodyA, *contact.bodyB);
			}
		}

		for (auto& cube : g_RigidCubes) {
			if (cube.inverseMass == 0) continue;
			cube.moveObject(cube.velocity * BackEnd::deltaTime);
			cube.IntegrateRotation(BackEnd::deltaTime);
			//cube.angularVelocity *= 0.999f;
		}
		for (auto& c : ContactManifold) {
			PositionalCorrection(c, *c.bodyA, *c.bodyB);
		}
	}

	bool AABBCheck(AABB a, AABB b) {
		bool overlap = (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
			(a.min.y <= b.max.y && a.max.y >= b.min.y) &&
			(a.min.z <= b.max.z && a.max.z >= b.min.z);

		return overlap;
	}

	Contact OBBCheck(OBB a, OBB b) {
		Contact info;
		info.colliding = false;
		info.depth = FLT_MAX;

		// Test face axes (6 total)
		for (int i = 0; i < 3; i++) {
			if (!overlapsOnAxis(info, a, b, a.axes[i], true)) {
				return info;
			}
			if (!overlapsOnAxis(info, a, b, -a.axes[i], true)) {
				return info;
			}
			if (!overlapsOnAxis(info, a, b, b.axes[i], true)) {
				return info;
			}
			if (!overlapsOnAxis(info, a, b, -b.axes[i], true)) {
				return info;
			}
		}

		// test edge-edge axes (9 total)
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				glm::vec3 axis = glm::cross(a.axes[i], b.axes[j]);
				if (glm::length(axis) < 0.001f) continue;
				axis = glm::normalize(axis);

				if (!overlapsOnAxis(info, a, b, axis, true)) {
					return info;
				}
			}
		}

		// now we have the minimum penetration axis, fix its direction
		glm::vec3 fromAtoB = b.position - a.position;
		if (glm::dot(info.normal, fromAtoB) < 0.0f) {
			info.normal = -info.normal;
		}

		info.colliding = true;
		return info;
	}

	void projectOBB(const OBB& obb, const glm::vec3& axis, float& min, float& max) {
		// project center
		float center = glm::dot(obb.position, axis);

		// calculate extent: sum of absolute projections of halfExtents along axis
		float extent =
			fabs(glm::dot(obb.axes[0], axis)) * obb.halfExtents.x +
			fabs(glm::dot(obb.axes[1], axis)) * obb.halfExtents.y +
			fabs(glm::dot(obb.axes[2], axis)) * obb.halfExtents.z;

		min = center - extent;
		max = center + extent;
	}

	bool overlapsOnAxis(Contact& colInf, const OBB& a, const OBB& b, const glm::vec3& axis, bool updateNormal) {
		float aMin, aMax, bMin, bMax;
		projectOBB(a, axis, aMin, aMax);
		projectOBB(b, axis, bMin, bMax);

		if (aMax < bMin || bMax < aMin) {
			return false;
		}

		float penetration = std::min(aMax, bMax) - std::max(aMin, bMin);

		if (updateNormal && penetration < colInf.depth) {
			colInf.depth = penetration;
			colInf.normal = axis;
		}

		return true;
	}

	std::vector<glm::vec3> GetFaceVertices(const glm::vec3& center,
		const glm::vec3 axes[3],
		const glm::vec3& halfExtents,
		const glm::vec3& faceNormal)
	{
		std::vector<glm::vec3> verts;
		verts.reserve(4);

		// find which local axis this normal corresponds to
		int maxIndex = 0;
		float maxDot = fabs(glm::dot(faceNormal, axes[0]));
		for (int i = 1; i < 3; i++) {
			float d = fabs(glm::dot(faceNormal, axes[i]));
			if (d > maxDot) {
				maxDot = d;
				maxIndex = i;
			}
		}

		// the major axis is "face axis"
		glm::vec3 faceAxis = axes[maxIndex];
		if (glm::dot(faceAxis, faceNormal) < 0.0f)
			faceAxis = -faceAxis; // make sure it points in the right direction

		glm::vec3 faceCenter = center + faceAxis * halfExtents[maxIndex];

		// the other two axes span the face
		int u = (maxIndex + 1) % 3;
		int v = (maxIndex + 2) % 3;
		glm::vec3 axisU = axes[u];
		glm::vec3 axisV = axes[v];

		verts.push_back(faceCenter + axisU * halfExtents[u] + axisV * halfExtents[v]);
		verts.push_back(faceCenter - axisU * halfExtents[u] + axisV * halfExtents[v]);
		verts.push_back(faceCenter - axisU * halfExtents[u] - axisV * halfExtents[v]);
		verts.push_back(faceCenter + axisU * halfExtents[u] - axisV * halfExtents[v]);

		return verts;
	}

	std::vector<glm::vec3> ClipPolygon(const std::vector<glm::vec3>& poly,
		const glm::vec3& planeNormal,
		float planeOffset)
	{
		std::vector<glm::vec3> out;
		int count = poly.size();

		for (int i = 0; i < count; i++) {
			glm::vec3 curr = poly[i];
			glm::vec3 prev = poly[(i + count - 1) % count];

			float currDist = glm::dot(planeNormal, curr) - planeOffset;
			float prevDist = glm::dot(planeNormal, prev) - planeOffset;

			bool currInside = currDist <= 0;
			bool prevInside = prevDist <= 0;

			if (currInside) {
				if (!prevInside) {
					// edge enters plane, add intersection
					float t = prevDist / (prevDist - currDist);
					out.push_back(prev + t * (curr - prev));
				}
				out.push_back(curr);
			}
			else if (prevInside) {
				// edge exits plane, add intersection
				float t = prevDist / (prevDist - currDist);
				out.push_back(prev + t * (curr - prev));
			}
		}

		return out;
	}

	std::vector<Contact> GenerateContacts(PhysicsBodyCube& A,
		PhysicsBodyCube& B,
		const Contact& satInfo)
	{
		std::vector<Contact> contacts;

		glm::vec3 n = satInfo.normal;
		if (glm::dot(n, B.position - A.position) < 0.0f)
			n = -n; // point from A into B

		// decide reference & incident
		float maxDotA = -1.0f; int faceA = 0;
		for (int i = 0; i < 3; i++) {
			float d = fabs(glm::dot(A.orientedBoundsBox.axes[i], n));
			if (d > maxDotA) { maxDotA = d; faceA = i; }
		}

		float maxDotB = -1.0f; int faceB = 0;
		for (int i = 0; i < 3; i++) {
			float d = fabs(glm::dot(B.orientedBoundsBox.axes[i], n));
			if (d > maxDotB) { maxDotB = d; faceB = i; }
		}

		bool refOnA = (maxDotA >= maxDotB);
		PhysicsBodyCube& Ref = refOnA ? A : B;
		PhysicsBodyCube& Inc = refOnA ? B : A;
		glm::vec3 refNormal = refOnA ? n : -n;

		// build incident face
		auto incidentVerts = GetFaceVertices(Inc.position, Inc.orientedBoundsBox.axes, Inc.orientedBoundsBox.halfExtents, -refNormal);

		// clip against reference side planes
		auto refVerts = GetFaceVertices(Ref.position, Ref.orientedBoundsBox.axes, Ref.orientedBoundsBox.halfExtents, refNormal);
		glm::vec3 refCenter = (refVerts[0] + refVerts[2]) * 0.5f;

		int refAxis = 0;
		float bestDot = fabs(glm::dot(refNormal, Ref.orientedBoundsBox.axes[0]));
		for (int i = 1; i < 3; i++) {
			float d = fabs(glm::dot(refNormal, Ref.orientedBoundsBox.axes[i]));
			if (d > bestDot) { bestDot = d; refAxis = i; }
		}
		int u = (refAxis + 1) % 3;
		int v = (refAxis + 2) % 3;

		// 4 side planes
		std::vector<std::pair<glm::vec3, float>> planes;
		planes.push_back({ Ref.orientedBoundsBox.axes[u], glm::dot(Ref.orientedBoundsBox.axes[u], refCenter) + Ref.orientedBoundsBox.halfExtents[u] });
		planes.push_back({ -Ref.orientedBoundsBox.axes[u], -glm::dot(Ref.orientedBoundsBox.axes[u], refCenter) + Ref.orientedBoundsBox.halfExtents[u] });
		planes.push_back({ Ref.orientedBoundsBox.axes[v], glm::dot(Ref.orientedBoundsBox.axes[v], refCenter) + Ref.orientedBoundsBox.halfExtents[v] });
		planes.push_back({ -Ref.orientedBoundsBox.axes[v], -glm::dot(Ref.orientedBoundsBox.axes[v], refCenter) + Ref.orientedBoundsBox.halfExtents[v] });

		auto clipped = incidentVerts;
		for (auto& p : planes) {
			const glm::vec3& pn = p.first;
			float po = p.second;
			clipped = ClipPolygon(clipped, pn, po);
			if (clipped.empty()) break;
		}

		// project contacts onto reference face plane
		float planeOffset = glm::dot(refNormal, refVerts[0]);
		for (auto& vtx : clipped) {
			float depth = glm::dot(refNormal, vtx) - planeOffset;
			if (depth <= 0.0f) {
				Contact c;
				c.colliding = true;
				c.point = vtx - depth * refNormal;
				c.normal = refNormal;
				c.depth = -depth;
				c.bodyA = &A;
				c.bodyB = &B;
				contacts.push_back(c);
			}
		}

		return contacts;
	}

	void PositionalCorrection(Contact& info, PhysicsBodyCube& a, PhysicsBodyCube& b) {
		// apply positional correction more conservatively
		const float percent = 0.8f; // Typically 0.2-0.8
		const float slop = 0.01f;

		// only correct penetrations deeper than the slop
		float correctionMagnitude = std::max(info.depth - slop, 0.0f);
		if (correctionMagnitude <= 0.0f) return;

		// apply correction
		glm::vec3 correction = info.normal * (correctionMagnitude * percent) / (a.inverseMass + b.inverseMass);

		a.position -= a.inverseMass * correction;
		b.position += b.inverseMass * correction;
	}
	
	void AccumulateVelocity(Contact& info, PhysicsBodyCube& a, PhysicsBodyCube& b) {
		glm::vec3 fromAtoB = b.position - a.position;
		if (glm::dot(info.normal, fromAtoB) < 0.0f) {
			info.normal = -info.normal;
		}

		glm::vec3 rA = info.point - a.position;
		glm::vec3 rB = info.point - b.position;

		glm::vec3 vA = a.velocity + glm::cross(a.angularVelocity, rA);
		glm::vec3 vB = b.velocity + glm::cross(b.angularVelocity, rB);
		glm::vec3 relativeVel = vB - vA;

		glm::vec3 n = glm::normalize(info.normal);
		float velAlongNormal = glm::dot(relativeVel, n);

		if (velAlongNormal > 0.0f)
			return; // bodies separating

		// normal impulse
		glm::vec3 rAxn = glm::cross(rA, n);
		glm::vec3 rBxn = glm::cross(rB, n);
		float angularA = glm::dot(rAxn, a.invInertiaWorld * rAxn);
		float angularB = glm::dot(rBxn, b.invInertiaWorld * rBxn);

		float slop = 0.01f;
		float beta = 0.2f;
		float bias = beta * std::max(info.depth - slop, 0.0f) / BackEnd::deltaTime;
		float j = -(velAlongNormal + bias) / (a.inverseMass + b.inverseMass + angularA + angularB);
		glm::vec3 impulse = j * n;

		// friction impulse
		glm::vec3 tangentVel = relativeVel - velAlongNormal * n;
		glm::vec3 frictionImpulse(0);
		if (glm::length(tangentVel) > 1e-6f) {
			glm::vec3 t = glm::normalize(tangentVel);
			glm::vec3 rAxt = glm::cross(rA, t);
			glm::vec3 rBxt = glm::cross(rB, t);
			float angularA_t = glm::dot(glm::cross(a.invInertiaWorld * rAxt, rA), t);
			float angularB_t = glm::dot(glm::cross(b.invInertiaWorld * rBxt, rB), t);
			float jt = -glm::dot(tangentVel, t) / (a.inverseMass + b.inverseMass + angularA_t + angularB_t);
			jt = glm::clamp(jt, -0.5f * j, 0.5f * j); // friction limit
			frictionImpulse = jt * t;
		}

		// apply impulses
		if (a.inverseMass > 0.0f) {
			a.velocity -= impulse + frictionImpulse;
			a.angularVelocity -= a.invInertiaWorld * (glm::cross(rA, impulse + frictionImpulse));
		}
		if (b.inverseMass > 0.0f) {
			b.velocity += impulse + frictionImpulse;
			b.angularVelocity += b.invInertiaWorld * (glm::cross(rB, impulse + frictionImpulse));
		}

		// rolling friction / angular damping
		float rollingFriction = 0.2f; // tweak this
		a.angularVelocity *= (1.0f - rollingFriction * BackEnd::deltaTime);
		b.angularVelocity *= (1.0f - rollingFriction * BackEnd::deltaTime);

		// tiny velocity cutoff
		if (glm::length(a.angularVelocity) < 1e-4f) a.angularVelocity = glm::vec3(0);
		if (glm::length(b.angularVelocity) < 1e-4f) b.angularVelocity = glm::vec3(0);
	}
}