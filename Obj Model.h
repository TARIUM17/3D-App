#pragma once

#include "BasicLibs.h"
#include "Mesh.h"

class ObjModel
{
private:
    std::vector<Mesh> meshes;
    glm::mat4 ObjModelMatrix;

public:
    ObjModel(char* path, std::vector<Texture>& textures, bool flipV = false, const glm::mat4& initialTransform = glm::mat4(1.0f));

    // Same logic as Mesh
    void Draw(Shader& shader, Camera& camera, glm::vec3& lightPos, glm::vec4& lightColor);
    
    // Basic functions
    void SetTransform(const glm::mat4& transform);
    void Translate(const glm::vec3& offset);
    void Rotate(const float angleRadians, const glm::vec3& axis);
    void Scale(const glm::vec3& factors);

    glm::mat4& getTransform();
    std::vector<Mesh>& getMeshes();

    void Delete();
};