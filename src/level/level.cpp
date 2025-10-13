#define GLM_ENABLE_EXPERIMENTAL
#include "level.h"




Level::Level() {

	



}



void Level::addChunk(glm::ivec2 chunkPos, LevelGen& levelGen) {
	uint64_t packedVal = encodeChunkCoords(static_cast<int32_t>(chunkPos.x), static_cast<int32_t>(chunkPos.y));

	if (!doesChunkExist(packedVal)) {


		chunks.emplace(packedVal, std::make_unique<Chunk>(chunkPos.x, chunkPos.y, levelGen));



	}




}
// bitpacking I think that's what its called
uint64_t Level::encodeChunkCoords(int32_t x, int32_t y) {
	uint64_t packed = (static_cast<uint64_t>(static_cast<uint32_t>(x)) << 32) | static_cast<uint64_t>(static_cast<uint32_t>(y));
	return packed;
}

glm::ivec2 Level::decodeChunkCoords(uint64_t packed) {
	int32_t y = static_cast<int32_t>(packed);
	int32_t x = static_cast<int32_t>(packed >> 32);

	return glm::ivec2(x, y);
}

bool Level::doesChunkExist(glm::ivec2 chunkPos) {
	uint64_t packedVal = encodeChunkCoords(static_cast<int32_t>(chunkPos.x), static_cast<int32_t>(chunkPos.y));

	if (chunks.contains(packedVal)) {
		return true;
	}
	else {
		return false;
	}


}

bool Level::doesChunkExist(uint64_t packedChunkPos) {
	if (chunks.contains(packedChunkPos)) {
		return true;
	}
	else {
		return false;
	}


}

void Level::draw(ShaderProgram& shaderProgram, glm::ivec2 org) {

	std::vector<uint64_t> chunksToDraw;

	for (int i = -4; i < 3; i++) {
		for (int j = -4; j < 3; j++) {

			glm::ivec2 chPos(org.x + i, org.y + j);
			
			uint64_t chPacked = encodeChunkCoords((int32_t)chPos.x, (int32_t)chPos.y);

			if (doesChunkExist(chPacked)) {
				chunksToDraw.push_back(chPacked);
			}

			
		}
	
	}
	

	for (uint64_t ch : chunksToDraw) {



		std::unique_ptr<Chunk>& chunk = chunks.at(ch);

		chunk->renderableObject.draw(shaderProgram);






		
	}

	

}


void Level::setBlock(BlockPos blockPos, int blockType) {
	uint64_t chunkPosPacked = this->encodeChunkCoords((int32_t)blockPos.chunkPos.x, (int32_t)blockPos.chunkPos.y);
	
	std::unique_ptr<Chunk>& chunk = chunks.at(chunkPosPacked);

	

	

	chunk->blocks[blockPos.blockPos.y][blockPos.blockPos.x][blockPos.blockPos.z] = blockType;
	chunk->updateChunk();





}