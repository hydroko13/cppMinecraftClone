
#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include "../shader/shader.h"
#include "../vertexBuffer/vertexBuffer.h"
#include "../elementBuffer/elementBuffer.h"
#include "../shaderProgram/shaderProgram.h"
#include "../vertexArray/vertexArray.h"
#include "../resourceLoader/resourceLoader.h"
#include <filesystem>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../renderableObject/renderableObject.h"
#include "../mesh/mesh.h"
#include "../chunk/chunk.h"
#include "../transform/transform.h"
#include "../camera/camera.h"
#include "../texture/texture.h"


#include <random>
#include <memory>


#pragma once

class DDA {
public:

	glm::fvec3 start;
	glm::fvec3 currentPos;
	glm::fvec3 currentDir;

	float xDist;
	float yDist;
	float zDist;

	float unitSize;
	int steps;



	DDA();

	void initialize(glm::fvec3 pos, glm::fvec3 direction_vector_normalized, float unitSize);

	void restartRay();

	void nextStep();





		

};