#pragma once
#include "BasicLibs.h"

class EBO
{
private:
	GLuint ID;

public:
	EBO(std::vector <GLuint>& indices);
	GLuint getID();
	void Bind();
	void Unbind();
	void Delete();
};

