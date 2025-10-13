cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(minecraftClone)

add_executable(${PROJECT_NAME}




${CMAKE_CURRENT_SOURCE_DIR}/glad/src/glad.c
${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/shader/shader.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/resourceLoader/resourceLoader.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/shaderProgram/shaderProgram.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/vertexBuffer/vertexBuffer.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/vertexArray/vertexArray.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/elementBuffer/elementBuffer.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/chunk/chunk.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/mesh/mesh.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/renderableObject/renderableObject.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/transform/transform.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/camera/camera.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/level/level.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/texture/texture.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/game/game.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/levelGen/levelGen.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dda/dda.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/blockpos/blockpos.cpp
)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/resources" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glfw-3.4/")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glm-master/")


target_link_libraries(${PROJECT_NAME} glfw)
target_link_libraries(${PROJECT_NAME} glm)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

