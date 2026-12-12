#include "VBO.h"

VBO::VBO(const void* vertices, GLsizeiptr size) {
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

}

GLuint VBO::getID() {
	return this->ID;
}

void VBO::Bind() {
	//binding VBO
	glBindBuffer(GL_ARRAY_BUFFER, ID);
}

void VBO::Unbind() {
	//removing current VBO
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::Delete() {
	glDeleteBuffers(1, &ID);
}