#define GLM_ENABLE_EXPERIMENTAL
#include "vertexArray.h"

VertexArray::VertexArray() {
	this->attributes = 0;
	glGenVertexArrays(1, &glarr);
}


void VertexArray::bind() {
	glBindVertexArray(glarr);
}

void VertexArray::addAttribute(int size, unsigned int type, bool normalized, int stride, void* offset) {
	this->bind();
	glVertexAttribPointer(attributes, size, type, normalized, stride, offset);
	glEnableVertexAttribArray(attributes);
	attributes++;
}

void VertexArray::cleanUp() {
	glDeleteVertexArrays(1, &glarr);
}