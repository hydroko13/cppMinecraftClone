#define GLM_ENABLE_EXPERIMENTAL
#include "camera.h"




Camera::Camera(glm::vec3 cameraPos, float yaw, float pitch) {
	this->cameraPos = cameraPos;

	this->yaw = yaw;
	this->pitch = pitch;

	this->cameraForward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	this->cameraForward.y = sin(glm::radians(pitch));
	this->cameraForward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));


}

void Camera::move(glm::vec3 offset) {
	this->cameraPos += offset;
}


void Camera::moveLocal(glm::vec3 offset) {

	glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::vec3 cameraRight = glm::normalize(glm::cross(cameraForward, worldUp));
	glm::vec3 cameraUp = glm::normalize(glm::cross(cameraRight, cameraForward));

	this->cameraPos += offset.x * cameraRight + offset.y * cameraUp + offset.z * cameraForward;
}





void Camera::rotate(float pitch, float yaw) {
	this->pitch += pitch;
	this->yaw += yaw;


	this->pitch = glm::fclamp(this->pitch, -89.9f, 89.9f);
}



glm::mat4 Camera::getView() {

	this->cameraForward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	this->cameraForward.y = sin(glm::radians(pitch));
	this->cameraForward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

	glm::mat4 view = glm::mat4(1.0f);
	


	

	return glm::lookAt(cameraPos, cameraPos + cameraForward, glm::vec3(0, 1, 0));

	return view;

}
