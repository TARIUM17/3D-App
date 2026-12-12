#pragma once
#include "BasicLibs.h"

struct Vertex {
	glm::vec3 Position;
	glm::vec3 Normals;
	glm::vec3 color;
	glm::vec2 texUV;
};

class VBO
{
private:
	GLuint ID;
public:
	VBO(std::vector<Vertex>& vertices);
	GLuint getID();
	void Bind();
	void Unbind();
	void Delete();
};

