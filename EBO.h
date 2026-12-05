#pragma once
#include "BasicLibs.h"

class EBO
{
private:
	GLuint ID;

public:
	EBO(GLuint* vertices, GLsizeiptr size);
	GLuint getID();
	void Bind();
	void Unbind();
	void Delete();
};

