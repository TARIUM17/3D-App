#pragma once
#include "BasicLibs.h"

class VBO
{
private:
	GLuint ID;
public:
	VBO(const void* vertices, GLsizeiptr size);
	GLuint getID();
	void Bind();
	void Unbind();
	void Delete();
};

