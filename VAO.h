#pragma once
#include "VBO.h"

class VAO 
{
private:
	GLuint ID;
public:
	VAO();
	GLuint getID();
	void LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset);
	void Bind();
	void Unbind();
	void Delete();
};

