
#pragma once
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
#include "../level/level.h"
#include <memory>
#include "../levelGen/levelGen.h"
#include "../dda/dda.h"
#include "../blockpos/blockpos.h"


#define RESOURCES_DIR "resources"



// void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    
// }




// void mouse_press_callback(GLFWwindow* window, int button, int action, int mods) {





//     glm::fvec3 ray(cam.cameraPos);

//     uint64_t oChunkPosPacked;
//     glm::ivec2 oChunkPos;
//     glm::ivec3 oBlockPos;

    
    

//     for (int i = 0; i < 250; i++) {
//         ray += cam.cameraForward * 0.01f;

//         glm::ivec2 chunkPos((int)floorf(ray.x / 8.0f), (int)floorf(ray.z / 8.0f));

        

//         glm::ivec3 blockPos((int)floorf(ray.x * 2), (int)floorf(ray.y * 2), (int)floorf(ray.z * 2));

//         std::cout << chunkPos.x << " " << chunkPos.y << std::endl;

//         glm::ivec3 blockPosInChunk(blockPos.x - (chunkPos.x * 16), blockPos.y, blockPos.z - (chunkPos.y * 16));

//         std::cout << blockPosInChunk.y << ", " << blockPosInChunk.y << ", " << blockPosInChunk.z << std::endl;



//         uint64_t packedPos = level.encodeChunkCoords(chunkPos.x, chunkPos.y);

    


//         if (level.doesChunkExist(packedPos)) {
//             std::unique_ptr<Chunk>& chunk = level.chunks.at(packedPos);

            
        

//             if (chunk->blocks[blockPosInChunk.y][blockPosInChunk.x][blockPosInChunk.z] != -1) {

//                 oChunkPosPacked = packedPos;
//                 oChunkPos = chunkPos;

//                 oBlockPos = blockPosInChunk;
                

//                 break;
//             }

            
//         }


        


//     }

//     std::unique_ptr<Chunk>& chunk = level.chunks.at(oChunkPosPacked);

//     chunk->blocks[oBlockPos.y][oBlockPos.x][oBlockPos.z] = -1;

//     chunk->updateChunk();
    
// }

class Game {

    public:

        LevelGen levelGen;
        Level level;
        Camera cam;
        GLFWwindow* window;
        const int width = 1024;
        const int height = 800;
        ResourceLoader resLoader;
        DDA dda;
        glm::mat4 proj;
        glm::mat4 view;
        BlockPos blockLookingAt;
        BlockPos blockLookingAtNeighbor;
        float dt = 0.0f;
        float lastTime = 0.0f;
        double mx = 0.0;
        double my = 0.0;
        ShaderProgram shaderProgram;
        Texture blocksTexture;
        

            

        Game();

        void run();

        static void mouseClick(GLFWwindow* window, int button, int action, int mods);


};
