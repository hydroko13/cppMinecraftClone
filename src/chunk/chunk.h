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
#include "../renderableObject/renderableObject.h"
#include "../transform/transform.h"
#include <random>
#include <PerlinNoise.hpp>
#include "../levelGen/levelGen.h"

class Chunk {
	public:
		int chunk_x;
		int chunk_y;
		int8_t blocks[256][16][16];
		LevelGen& levelGen;


		RenderableObject renderableObject;



		Chunk(int x, int y, LevelGen& levelGen);

		Mesh calculateMesh();
		
		void generateChunk(LevelGen& levelGen);

		void updateChunk();

		void cleanUp();

};