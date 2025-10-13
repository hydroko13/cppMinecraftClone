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
#include <random>
#include "../chunk/chunk.h"
#include <unordered_map>
#include <utility>
#include <cstdint>
#include <PerlinNoise.hpp>
#include <memory>
#include <vector>
#include "../levelGen/levelGen.h"
#include "../blockpos/blockpos.h"



class Level {
public:
	std::unordered_map<uint64_t, std::unique_ptr<Chunk>> chunks;



	
	

	Level();

	

	void addChunk(glm::ivec2 chunkPos, LevelGen& levelGen);
	
	uint64_t encodeChunkCoords(int32_t x, int32_t y);
	glm::ivec2 decodeChunkCoords(uint64_t packed);
	bool doesChunkExist(glm::ivec2 chunkPos);

	bool doesChunkExist(uint64_t packedChunkPos);
	

	void draw(ShaderProgram& shaderProgram, glm::ivec2 org);

	void setBlock(BlockPos blockPos, int blockType);


};