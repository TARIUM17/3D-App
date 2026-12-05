#pragma once
#include "BasicLibs.h"

std::string getFileContent(const char* file);
void compileErrors(unsigned int shader, const char* type);

class Shader
{
private:
	GLuint ID;
public:
	Shader(const char* vertexFile, const char* fragmentFile);
	GLuint getID();
	void Activate();
	void Delete();
};