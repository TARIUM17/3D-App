#pragma once
#include "ShaderClass.h"
class Texture
{
private:
	GLuint ID, unit; 
	const char* type;
public:
	Texture(char* image, const char* texType, GLuint slot, GLenum format, GLenum pixelType, bool invertChannel = false);
	GLuint& getID();
	void setID(GLuint& ID);
	const char* getTextureType();
	void texUnit(Shader& shader, const char* uniform, GLuint unit);
	void Bind();
	void Unbind();
	void Delete();
};

