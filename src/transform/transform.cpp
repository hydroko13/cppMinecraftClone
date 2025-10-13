#define GLM_ENABLE_EXPERIMENTAL
#include "transform.h"



Transform::Transform(glm::vec3 position, glm::quat rot, glm::vec3 scale) {
	this->position = position;
	this->rot = rot;
	this->scale = scale;
}

glm::mat4 Transform::getMatrix() {
	glm::mat4 model = glm::mat4(1.0f);

	model = glm::translate(model, this->position);
	model = model * glm::toMat4(this->rot);

	model = glm::scale(model, this->scale);

	return model;

}




void Transform::rotate(float angle, glm::vec3 axis) {
	glm::quat newRot = glm::angleAxis(angle, axis);

	this->rot = this->rot * newRot;
}



void Transform::move(glm::vec3 offset) {
	this->position += offset;
}




