#define GLM_ENABLE_EXPERIMENTAL
#include "mesh.h"



Mesh::Mesh(std::vector<glm::fvec3> vertices, std::vector <glm::fvec2> textureCoordinates, std::vector<unsigned int> indices) {

	this->vertices = vertices;
	this->textureCoordinates = textureCoordinates;
	this->indices = indices;

}

std::vector<float> Mesh::getVertData() {

	std::vector<float> result;

	for (int i = 0; i < vertices.size(); i++) {
		glm::fvec3 vertPos = vertices[i];
		glm::fvec2 texCoord = textureCoordinates[i];

		result.push_back(vertPos.x);
		result.push_back(vertPos.y);
		result.push_back(vertPos.z);
		result.push_back(texCoord.x);
		result.push_back(texCoord.y);



	}

	return result;

}

