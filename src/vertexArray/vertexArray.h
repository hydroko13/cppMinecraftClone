#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


class VertexArray {

	public:
		unsigned int glarr;

		int attributes;


		VertexArray();

		void bind();

		void addAttribute(int size, unsigned int type, bool normalized, int stride, void* offset);
		
		void cleanUp();



		

};