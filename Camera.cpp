#include "Camera.h"

Camera::Camera(unsigned int& width, unsigned int& height, glm::vec3 Position)
	:width(width), height(height), Position(Position) {
	Orientation = glm::vec3(0.0f, 0.0f, -1.0f);

	Up = glm::vec3(0.0f, 1.0f, 0.0f);
	Right = glm::vec3(1.0f, 0.0f, 0.0f);

	Distance = baseDistance;
	Target = baseTarget;

	cameraMatrix = glm::mat4(1.0f);
	scrollDelta = 0.0f;
}

void Camera::SetViewportSize(unsigned int& newWidth, unsigned int& newHeight) {
	if (newHeight == 0) return;
	this->width = newWidth;
	this->height = newHeight;
}

glm::vec3 Camera::getPosition() {
	return this->Position;
}

void Camera::UpdateMatrix(float FOV, float near, float far) {
	glm::mat4 view(1.0f);
	glm::mat4 projection(1.0f);

	view = glm::lookAt(Position, Position + Orientation, Up);
	projection = glm::perspective(glm::radians(FOV), (float)width / float(height), near, far);

	cameraMatrix = projection * view;
}

void Camera::Matrix(Shader& shader, const char* uniform) {
	//
	glUniformMatrix4fv(glGetUniformLocation(shader.getID(), uniform), 1, GL_FALSE, glm::value_ptr(cameraMatrix));
}

void Camera::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
	Camera* cam = static_cast<Camera*>(glfwGetWindowUserPointer(window));

	if (cam)
		cam->scrollDelta += static_cast<float>(yoffset);
}

void Camera::Inputs(GLFWwindow* window) {
	// Reset pivot 
	if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
		Target = baseTarget;
		Distance = baseDistance;
		Position = Target - Orientation * Distance;
	}
	if (scrollDelta != 0.0f) {
		Distance -= scrollDelta * (Distance * 0.1f);
		Distance = glm::max(Distance, 0.1f);
		Position = Target - Orientation * Distance;
		scrollDelta = 0.0f;
	}
	bool isAlt = (glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS);
	bool isLMB = (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS);
	bool isMMB = (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS);
	bool isRMB = (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS);
	if (isAlt && (isLMB || isMMB || isRMB)) {
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

		// locker
		if (firstTimePressed) {
			glfwSetCursorPos(window, (width / 2.0), (height / 2.0));
			firstTimePressed = false;
		}

		double mouseX, mouseY;
		glfwGetCursorPos(window, &mouseX, &mouseY);

		// Cursor displascement due to previous frame
		float deltaX = (float)(mouseX - (width / 2.0)) / width;
		float deltaY = (float)(mouseY - (height / 2.0)) / height;

		// Local axes X & Y
		glm::vec3 right = glm::normalize(glm::cross(Orientation, Up));
		glm::vec3 cameraUp = glm::normalize(glm::cross(right, Orientation));

		// I used maya-controls as a base
		// ==========
		// TUMBLE
		// ==========
		if(isLMB) {
			float rotateX = sensitivity * deltaY;
			float rotateY = sensitivity * deltaX;

			// Pitch
			glm::vec3 newOrientation = glm::rotate(
				Orientation,
				glm::radians(-rotateX),
				glm::normalize(glm::cross(Orientation, Up))
			);

			// no bottleroll
			if (!((glm::angle(newOrientation, Up) <= glm::radians(5.0f)) || 
				(glm::angle(newOrientation, -Up) <= glm::radians(5.0f))))
				Orientation = newOrientation;

			// Yaw
			Orientation = glm::rotate(Orientation, glm::radians(-rotateY), Up);
		}
		// ==========
		// PAN
		// ==========
		else if (isMMB) {
			float panFactor = Distance * 1.2f;
			glm::vec3 move = (-right * deltaX * panFactor) + (cameraUp * deltaY * panFactor);

			Target += move; // Pivot also moves
		}
		// ==========
		// ZOOM
		// ==========
		else if (isRMB) {
			float zoomDelta = (deltaX - deltaY) * Distance * zoomSpeed; 
			Distance -= zoomDelta;
			Distance = glm::max(Distance, 0.1f);
		}
		
		// Recalculate camera position
		Position = Target - Orientation * Distance;

		glfwSetCursorPos(window, (width / 2.0), (height / 2.0));
	}
	else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		firstTimePressed = true;
	}
}