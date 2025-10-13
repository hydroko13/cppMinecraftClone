#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class VertexBuffer {
	public:
		unsigned int glbuf;
		unsigned int drawType;



		VertexBuffer(unsigned int drawType);

		void bind();

		void setData(float vertices[], int size);
		
		void clearData();

		void cleanUp();



};