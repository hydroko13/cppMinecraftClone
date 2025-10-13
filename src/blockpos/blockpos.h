#pragma once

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
#include "../levelGen/levelGen.h"

class BlockPos {
public:

	glm::ivec2 chunkPos;
	glm::ivec3 blockPos;
	bool noBlockPos = true;


	BlockPos();
	BlockPos(glm::ivec2 chunkPos, glm::ivec3 blockPos);

};