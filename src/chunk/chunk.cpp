#define GLM_ENABLE_EXPERIMENTAL
#include "chunk.h"

// BLOCK TEXTURE ATLAS ROWS
#define BLOCKTEX_ATLAS_ROWS 8



Chunk::Chunk(int x, int y, LevelGen& levelG) : renderableObject(calculateMesh(),
	Transform(glm::fvec3(0.0f, 0.0f, 0.0f),
	glm::quat(glm::fvec3(0.0f, 0.0f, 0.0f)),
	glm::fvec3(1.0f, 1.0f, 1.0f)
	)),
	levelGen(levelG)
{

	this->chunk_x = x;
	this->chunk_y = y;
	

	

	generateChunk(levelGen);

	//this->renderableObject.clearVBO();

	this->renderableObject.mesh = calculateMesh();

	this->renderableObject.updateVBO();


}



void Chunk::generateChunk(LevelGen& levelGen) {
	
	float noiseResult[16][16];

	float biomeResult = (float)levelGen.biomeNoiseGeneratorOverworld.octave2D_11((double)(((float)chunk_x)*0.08f), (double)(((float)chunk_y)*0.08f), 3);

	int forest = false;

	if (biomeResult > 0.0f) {
		forest = true;
	}



	for (int x = 0; x < 16; x++) {
		for (int z = 0; z < 16; z++) {
			
			glm::fvec2 pos = glm::fvec2(chunk_x * 0.5 * 16 + (x * 0.5), chunk_y * 0.5 * 16 + (z * 0.5));

			float noiseResult2 = (float)levelGen.noiseGeneratorOverworld.octave2D_11((double)(pos.x*0.08f), (double)(pos.y*0.08f), 3);

			

			noiseResult[x][z] = noiseResult2;

			

		}
	}
	
	


	for (int y = 0; y < 256; y++) {
		for (int x = 0; x < 16; x++) {
			for (int z = 0; z < 16; z++) {

				
			
				

				int grass_height = (int)(noiseResult[x][z]*7)+63;

				
				if (y < grass_height-4) {

					blocks[y][x][z] = (int8_t) 5;
				}
				else if (y < grass_height) {

					blocks[y][x][z] = (int8_t) 6;
				}
				else if (y == grass_height) {
					blocks[y][x][z] = (int8_t) 7;
				}
				
				else {
					blocks[y][x][z] = (int8_t)-1;




				
				}

				
					

				
				
			}
		}
	}
	if (forest) {
		for (int y = 0; y < 256; y++) {
			for (int x = 0; x < 16; x++) {
				for (int z = 0; z < 16; z++) {




					bool make_tree = false;

					int grass_height = (int)(noiseResult[x][z] * 7) + 63;

					if ((float)levelGen.noiseGeneratorOverworld.noise2D_01((double)x + 52 + (chunk_x * 16), (double)z + 52 + (chunk_y * 16)) > 0.695f) {
						make_tree = true;
					}



					if (make_tree && (y == grass_height + 1)) {

						if (x > 0 && x < 15) {
							if (z > 0 && z < 15) {
								// LOGS (TREE LOGS)
								blocks[y][x][z] = 3;
								blocks[y + 1][x][z] = 3;
								blocks[y + 2][x][z] = 3;
								blocks[y + 3][x][z] = 3;


								// LEAVES
								blocks[y + 2][x - 1][z] = 2;
								blocks[y + 2][x + 1][z] = 2;
								blocks[y + 2][x][z - 1] = 2;
								blocks[y + 2][x][z + 1] = 2;
								blocks[y + 2][x - 1][z + 1] = 2;
								blocks[y + 2][x + 1][z - 1] = 2;
								blocks[y + 2][x - 1][z - 1] = 2;
								blocks[y + 2][x + 1][z + 1] = 2;

								blocks[y + 3][x - 1][z] = 2;
								blocks[y + 3][x + 1][z] = 2;
								blocks[y + 3][x][z - 1] = 2;
								blocks[y + 3][x][z + 1] = 2;
								blocks[y + 3][x - 1][z + 1] = 2;
								blocks[y + 3][x + 1][z - 1] = 2;
								blocks[y + 3][x - 1][z - 1] = 2;
								blocks[y + 3][x + 1][z + 1] = 2;

								blocks[y + 4][x - 1][z] = 2;
								blocks[y + 4][x + 1][z] = 2;
								blocks[y + 4][x][z - 1] = 2;
								blocks[y + 4][x][z + 1] = 2;
								blocks[y + 4][x][z] = 2;

							}
						}

					}

				}
			}
		}
	}
	

}

Mesh Chunk::calculateMesh() {

	std::vector<glm::fvec3> vertices;
	std::vector<unsigned int> indices;
	std::vector<glm::fvec2> texCoords;
	

	int i = 0;

	for (int y = 0; y < 256; y++) {
		for (int x = 0; x < 16; x++) {
			for (int z = 0; z < 16; z++) {

				int8_t blockId = blocks[y][x][z];

				bool include_left_face = true;
				bool include_right_face = true;
				bool include_top_face = true;
				bool include_bottom_face = true;
				bool include_front_face = true;
				bool include_back_face = true;


				if ((x - 1) > -1) {
					if (blocks[y][x - 1][z] != -1) {
						include_left_face = false;
					}
				}
				if ((x + 1) < 16) {
					if (blocks[y][x + 1][z] != -1) {
						include_right_face = false;
					}

				}


				if ((z - 1) > -1) {
					if (blocks[y][x][z - 1] != -1) {
						include_front_face = false;
					}
				}
				if ((z + 1) < 16) {
					if (blocks[y][x][z + 1] != -1) {
						include_back_face = false;
					}

				}

				if ((y - 1) > -1) {
					if (blocks[y - 1][x][z] != -1) {
						include_bottom_face = false;
					}
				}
				if ((y + 1) < 256) {
					if (blocks[y + 1][x][z] != -1) {
						include_top_face = false;
					}

				}

				if (blockId != -1) {
					glm::fvec3 corner_vert = glm::fvec3(chunk_x * 0.5 * 16 + (x * 0.5), y * 0.5, chunk_y * 0.5 * 16 + (z * 0.5));

					
					if (include_left_face) {
						// LEFT FACE
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.0f));
						texCoords.push_back(glm::fvec2(0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f+0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f+0.125f, (1.0f/BLOCKTEX_ATLAS_ROWS) * (blockId+1)));
						texCoords.push_back(glm::fvec2(0.125f, (1.0f/BLOCKTEX_ATLAS_ROWS) * (blockId+1)));
						indices.push_back(0 + i);
						indices.push_back(1 + i);
						indices.push_back(2 + i);
						indices.push_back(2 + i);
						indices.push_back(3 + i);
						indices.push_back(0 + i);
						i += 4;
					}
					

					if (include_right_face) {
						// RIGHT FACE
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.0f));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId + 1)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId + 1)));
						indices.push_back(2 + i);
						indices.push_back(1 + i);
						indices.push_back(0 + i);
						indices.push_back(0 + i);
						indices.push_back(3 + i);
						indices.push_back(2 + i);
						i += 4;
					}
					

					if (include_top_face) {
						// TOP FACE
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.0f));
						texCoords.push_back(glm::fvec2(0.0f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId)));
						texCoords.push_back(glm::fvec2(0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId + 1)));
						texCoords.push_back(glm::fvec2(0.0f, (1.0f / BLOCKTEX_ATLAS_ROWS) * (blockId + 1)));
						indices.push_back(0 + i);
						indices.push_back(1 + i);
						indices.push_back(2 + i);
						indices.push_back(2 + i);
						indices.push_back(3 + i);
						indices.push_back(0 + i);
						i += 4;
					}
					if (include_bottom_face) {
						// BOTTOM FACE
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.5));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));
						indices.push_back(0 + i);
						indices.push_back(1 + i);
						indices.push_back(2 + i);
						indices.push_back(2 + i);
						indices.push_back(3 + i);
						indices.push_back(0 + i);
						i += 4;
					}
					if (include_front_face) {
						// FRONT FACE
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.0f));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.0f));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));
						indices.push_back(2 + i);
						indices.push_back(1 + i);
						indices.push_back(0 + i);
						indices.push_back(0 + i);
						indices.push_back(3 + i);
						indices.push_back(2 + i);
						i += 4;
					}

					if (include_back_face) {
						// BACK FACE
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.0f, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.0f, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.5, 0.5, 0.5));
						vertices.push_back(corner_vert + glm::vec3(0.0f, 0.5, 0.5));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));
						texCoords.push_back(glm::fvec2(0.125f + 0.125f + 0.125f + 0.125f, (1.0f / BLOCKTEX_ATLAS_ROWS)* (blockId + 1)));

						indices.push_back(0 + i);
						indices.push_back(1 + i);
						indices.push_back(2 + i);
						indices.push_back(2 + i);
						indices.push_back(3 + i);
						indices.push_back(0 + i);
						i += 4;
					}
				}
				
				
			}
		}
	}



	return Mesh(vertices, texCoords, indices);

}

void Chunk::cleanUp() {

	this->renderableObject.cleanUp();
}

void Chunk::updateChunk() {
	renderableObject.mesh = calculateMesh();
	renderableObject.clearVBO();
	renderableObject.updateVBO();
}