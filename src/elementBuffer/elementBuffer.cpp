#define GLM_ENABLE_EXPERIMENTAL
#include "elementBuffer.h"

ElementBuffer::ElementBuffer(unsigned int drawType) {
	glGenBuffers(1, &ebo);
	this->drawType = drawType;
}

void ElementBuffer::bind() {
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
}

void ElementBuffer::setData(unsigned int indices[], int size) {
	this->bind();
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, drawType);
}