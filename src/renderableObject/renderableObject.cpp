#define GLM_ENABLE_EXPERIMENTAL
#include "renderableObject.h"




RenderableObject::RenderableObject(Mesh mesh, Transform transform) : mesh(mesh), transform(transform), vertexBuffer(GL_STATIC_DRAW), elementBuffer(GL_STATIC_DRAW) {
	vertexArray.bind();

	std::vector<float> vertData = mesh.getVertData();


	vertexBuffer.setData(vertData.data(), vertData.size() * sizeof(float));

	vertexArray.addAttribute(3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)0);
	vertexArray.addAttribute(2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(3 * sizeof(float)));

	elementBuffer.setData(mesh.indices.data(), mesh.indices.size() * sizeof(unsigned int));



}

// Updates VBO to match the data in mesh
void RenderableObject::updateVBO() {
	vertexArray.bind();

	std::vector<float> vertData = mesh.getVertData();



	vertexBuffer.setData(vertData.data(), vertData.size() * sizeof(float));
	elementBuffer.setData(mesh.indices.data(), mesh.indices.size() * sizeof(unsigned int));

}

void RenderableObject::draw(ShaderProgram shaderProgram) {

	shaderProgram.use();

	shaderProgram.setUniform_mat4f("model", this->transform.getMatrix());

	this->vertexBuffer.bind();
	this->vertexArray.bind();

	glDrawElements(GL_TRIANGLES, this->mesh.indices.size(), GL_UNSIGNED_INT, 0);

}



void RenderableObject::clearVBO() {
	
	this->vertexBuffer.clearData();
	this->updateVBO();


}

void RenderableObject::cleanUp() {
	this->vertexBuffer.cleanUp();
	this->vertexArray.cleanUp();

}