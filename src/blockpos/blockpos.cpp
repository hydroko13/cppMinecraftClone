#define GLM_ENABLE_EXPERIMENTAL
#include "blockpos.h"

BlockPos::BlockPos(glm::ivec2 chunkPos, glm::ivec3 blockPos) {
	this->chunkPos = chunkPos;
	this->blockPos = blockPos;
	noBlockPos = false;
}

BlockPos::BlockPos() {
	noBlockPos = true;
}