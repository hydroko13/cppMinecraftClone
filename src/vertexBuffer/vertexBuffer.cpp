#define GLM_ENABLE_EXPERIMENTAL
#include "vertexBuffer.h"


VertexBuffer::VertexBuffer(unsigned int drawType) {
	glGenBuffers(1, &glbuf);
	this->drawType = drawType;

}

void VertexBuffer::bind() {
	glBindBuffer(GL_ARRAY_BUFFER, glbuf);
}

void VertexBuffer::setData(float vertices[], int size) {
	this->bind();
	glBufferData(GL_ARRAY_BUFFER, size, vertices, drawType);
}

void VertexBuffer::clearData() {

	int d;

	glGetBufferParameteriv(this->glbuf, GL_BUFFER_SIZE, &d);

	std::cout << "Clearing vertex buffer of size: " << d << std::endl;

	this->bind();

	glBufferData(GL_ARRAY_BUFFER, d, NULL, GL_STREAM_DRAW);






}

void VertexBuffer::cleanUp() {
	glDeleteBuffers(1, &glbuf);
}