#pragma once

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


class ElementBuffer {
	
	public:
		unsigned int ebo;
		unsigned int drawType;

		ElementBuffer(unsigned int drawType);


		void setData(unsigned int indices[], int size);
		
		void bind();






};