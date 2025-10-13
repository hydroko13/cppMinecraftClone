#pragma once



#include <iostream>
#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/quaternion.hpp>
#include <array>


class Transform {

	public:
		glm::vec3 position;
		glm::quat rot;
		glm::vec3 scale;

		

		Transform(glm::vec3 position, glm::quat rot, glm::vec3 scale);

		glm::mat4 getMatrix();



		void rotate(float angle, glm::vec3 axis);


		void move(glm::vec3 offset);
		

					
};