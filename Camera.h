#pragma once
#include "BasicLibs.h"
#include "ShaderClass.h"

class Camera
{
private:
	glm::vec3 Position;
	glm::vec3 Orientation;

	// World axes X & Y
	glm::vec3 Up;
	glm::vec3 Right;

	// Pivot
		// base params
	glm::vec3 baseTarget = glm::vec3(0.0f, 0.0f, 0.0f);
	float baseDistance = 5.0f;
		// changeable params
	glm::vec3 Target;
	float Distance;
	
	float zoomSpeed = 1.5f;
	glm::mat4 cameraMatrix;

	bool firstTimePressed;

	unsigned int height, width;
	float sensitivity = 50.0f;

	float scrollDelta;
public:
	static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
	Camera(unsigned int& width, unsigned int& height, glm::vec3 Position);
	void SetViewportSize(unsigned int& newWidth, unsigned int& newHeight);
	glm::vec3 getPosition();
	void UpdateMatrix(float FOV, float near, float far);
	void Matrix(Shader& shader, const char* uniform);
	void Inputs(GLFWwindow* window);
};

