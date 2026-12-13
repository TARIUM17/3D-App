#pragma once
#include "VAO.h"
#include "EBO.h"
#include "Camera.h"
#include "Texture.h"

class Mesh
{
private:
	std::vector <Vertex> vertices;
	std::vector <GLuint> indices;
	std::vector <Texture> textures;

	VAO VAO;
public:
	Mesh(std::vector <Vertex>& vertices, std::vector <GLuint>& indices, std::vector <Texture>& textures);
	std::vector <Vertex>& getVertices();
	std::vector <GLuint>& getIndices();
	std::vector <Texture>& getTextures();
	// Draws the mesh
	void Draw(Shader& shader, Camera& camera);
};

