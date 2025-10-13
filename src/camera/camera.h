#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "../mesh/mesh.h"
#include "../transform/transform.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/quaternion.hpp>






class Camera {
public:

	glm::vec3 cameraPos;
	glm::vec3 cameraForward;
	float yaw;
	float pitch;


	Camera(glm::vec3 cameraPos, float yaw, float pitch);
	void move(glm::vec3 offset);
	void moveLocal(glm::vec3 offset);

	void rotate(float pitch, float yaw);


	glm::mat4 getView();
};
