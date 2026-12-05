#pragma once
#include "ShaderClass.h"
class Texture
{
private:
	GLuint ID;
	GLenum type;
public:
	Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType);
	GLuint getID();
	GLenum getTextureType();
	void texUnit(Shader& shader, const char* uniform, GLuint unit);
	void Bind();
	void Unbind();
	void Delete();
};

