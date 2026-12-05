#pragma once
#include "BasicLibs.h"

class VBO
{
private:
	GLuint ID;
public:
	VBO(GLfloat* vertices, GLsizeiptr size);
	GLuint getID();
	void Bind();
	void Unbind();
	void Delete();
};

