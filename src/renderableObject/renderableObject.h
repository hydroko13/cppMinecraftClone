#pragma once

#include <iostream>
#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/quaternion.hpp>
#include <array>
#include "../mesh/mesh.h"
#include "../transform/transform.h"
#include "../vertexArray/vertexArray.h"
#include "../vertexBuffer/vertexBuffer.h"
#include "../elementBuffer/elementBuffer.h"
#include "../shaderProgram/shaderProgram.h"

class RenderableObject {

	public:

		Mesh mesh;
		Transform transform;
		VertexArray vertexArray;
		VertexBuffer vertexBuffer;
		ElementBuffer elementBuffer;

		RenderableObject(Mesh mesh, Transform transform);

		// Updates VBO to match the data in mesh
		void updateVBO();

		void clearVBO();

		void cleanUp();

		void draw(ShaderProgram shaderProgram);

		// bind the vao
		// set the vertex data to vbo
		// setup vao attributes
		// setup ebo indices and stuff


};