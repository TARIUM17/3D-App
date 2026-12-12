#pragma once
#include "ShaderClass.h"
class Texture
{
private:
	GLuint ID, unit; 
	GLenum type;
public:
	Texture(const char* image, GLenum texType, GLuint slot, GLenum format, GLenum pixelType);
	GLuint getID();
	GLenum getTextureType();
	void texUnit(Shader& shader, const char* uniform, GLuint unit);
	void Bind();
	void Unbind();
	void Delete();
};

