#include "Texture.h"

Texture::Texture(char* image, const char* texType, GLuint slot, GLenum format, GLenum pixelType, bool invertChannel) {
	type = texType;

	stbi_set_flip_vertically_on_load(true);
	int imgWidth, imgHeight, numChannels;
	unsigned char* bytes = stbi_load(image, &imgWidth, &imgHeight, &numChannels, 0);
	if (!bytes) {
		std::cout << "Failed to load texture image: " << image << "\n";
		return;
	}

	if (invertChannel && numChannels > 0) {
		const size_t pixelCount = imgWidth * imgHeight;
		const int channelsToInvert = (numChannels == 4 || numChannels == 2) ? (numChannels - 1) : numChannels;

		for (size_t p = 0; p < pixelCount; ++p) {
			const size_t base = p * numChannels;
			for (int c = 0; c < channelsToInvert; ++c) {
				bytes[base + c] = static_cast<unsigned char>(255 - bytes[base + c]);
			}
		}
	}

	glGenTextures(1, &ID);
	glActiveTexture(GL_TEXTURE0 + slot);
	unit = slot;
	glBindTexture(GL_TEXTURE_2D, ID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	//Format checker
	GLenum internalFormat = format;
	GLenum imageFormat = format;
	if (numChannels == 4) {
		internalFormat = GL_RGBA;
		imageFormat = GL_RGBA;
	}
	else if (numChannels == 3) {
		internalFormat = GL_RGB;
		imageFormat = GL_RGB;
	}
	else if (numChannels == 1) {
		internalFormat = GL_RED;
		imageFormat = GL_RED;
	}

	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, imgWidth, imgHeight, 0, imageFormat, pixelType, bytes);
	glGenerateMipmap(GL_TEXTURE_2D);

	stbi_image_free(bytes);
	glBindTexture(GL_TEXTURE_2D, 0);
}

GLuint& Texture::getID() {
	return this->ID;
}

void Texture::setID(GLuint& ID) {
	this->ID = ID;
}

const char* Texture::getTextureType() {
	return this->type;
}

void Texture::texUnit(Shader& shader, const char* uniform, GLuint unit) {
	shader.Activate();
	GLuint texUni = glGetUniformLocation(shader.getID(), uniform);
	glUniform1i(texUni, unit);
}

void Texture::Bind() {
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::Unbind() {
	glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Delete() {
	glDeleteTextures(1, &ID);
}