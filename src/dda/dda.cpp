
#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <glad/glad.h>
#include <algorithm>
#include "dda.h"




DDA::DDA() {

}

void DDA::initialize(glm::fvec3 pos, glm::fvec3 direction_vector_normalized, float unitSize) {
	this->start = pos;
	this->currentDir = direction_vector_normalized;
	this->restartRay();
	this->unitSize = unitSize;
}

void DDA::restartRay() {
	this->currentPos = start;
	this->steps = 0;
}



void DDA::nextStep() {
	glm::fvec3 unitCoords(currentPos.x / this->unitSize, currentPos.y / this->unitSize, currentPos.z / this->unitSize);
	if (steps == 0) {
		glm::fvec3 truncatedPos = glm::floor(unitCoords);

		glm::fvec3 aPos(unitCoords.x - truncatedPos.x, unitCoords.y - truncatedPos.y, unitCoords.z - truncatedPos.z);


		
		

		glm::fvec3 tempVec(this->currentPos);
				
		this->currentPos += glm::fvec3(0.0f, aPos.y, 0.0f) * this->unitSize;
		yDist = glm::distance(this->currentPos, start);
		this->currentPos = tempVec;

		this->currentPos += glm::fvec3(aPos.x, 0.0f, 0.0f) * this->unitSize;
		xDist = glm::distance(this->currentPos, start);
		this->currentPos = tempVec;

		this->currentPos += glm::fvec3(0.0f, 0.0f, aPos.z) * this->unitSize;
		zDist = glm::distance(this->currentPos, start);
		this->currentPos = tempVec;

		if (xDist > yDist && xDist > zDist) {
			this->currentPos += this->currentDir * xDist;

		}

		if (yDist > xDist && yDist > zDist) {
			this->currentPos += this->currentDir * yDist;
		}

		if (zDist > xDist && zDist > yDist) {
			this->currentPos += this->currentDir * zDist;
		}

	}
	else {

		if (xDist > yDist && xDist > zDist) {
			this->currentPos += glm::fvec3(1.0f, 0.0f, 0.0f) * this->unitSize;
			xDist = glm::distance(this->currentPos, start);
			

		}

		if (yDist > xDist && yDist > zDist) {
			this->currentPos += glm::fvec3(0.0f, 1.0f, 0.0f) * this->unitSize;
			yDist = glm::distance(this->currentPos, start);
		}

		if (zDist > xDist && zDist > yDist) {
			this->currentPos += glm::fvec3(0.0f, 0.0f, 1.0f) * this->unitSize;
			zDist = glm::distance(this->currentPos, start);
		}

	}
}


