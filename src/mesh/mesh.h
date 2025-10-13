#pragma once

#include <iostream>
#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <array>


class Mesh {
	public:

		std::vector<glm::fvec3> vertices;
		std::vector<glm::fvec2> textureCoordinates;
		std::vector<unsigned int> indices;

		Mesh(std::vector<glm::fvec3> vertices, std::vector <glm::fvec2> textureCoordinates, std::vector<unsigned int> indices);




		std::vector<float> getVertData();
};