#include "Obj Model.h"

#include <fstream>
#include <sstream>
#include <unordered_map>

void parseFaceElement(std::string& element, int& vIdx, int& vtIdx, int& vnIdx) {
    vIdx = 0;
    vtIdx = 0;
    vnIdx = 0;

    size_t firstSlash = element.find('/');
    if (firstSlash == std::string::npos) {
        vIdx = std::atoi(element.c_str());
        return;
    }

    vIdx = std::atoi(element.substr(0, firstSlash).c_str());

    size_t secondSlash = element.find('/', firstSlash + 1);
    if (secondSlash == std::string::npos) {
        std::string vtStr = element.substr(firstSlash + 1);
        if (!vtStr.empty())
            vtIdx = std::atoi(vtStr.c_str());
        return;
    }

    std::string vtStr = element.substr(firstSlash + 1, secondSlash - firstSlash - 1);
    std::string vnStr = element.substr(secondSlash + 1);

    if (!vtStr.empty())
        vtIdx = std::atoi(vtStr.c_str());
    if (!vnStr.empty())
        vnIdx = std::atoi(vnStr.c_str());
}

size_t resolveIndex(int rawIndex, size_t count) {
    if (rawIndex > 0)
        return static_cast<size_t>(rawIndex - 1);
    if (rawIndex < 0) {
        long long idx = static_cast<long long>(count) + rawIndex;
        return idx >= 0 ? static_cast<size_t>(idx) : 0;
    }
    return 0;
}

Mesh buildMeshFromOBJ(const std::string& path, std::vector<Texture>& textures, bool flipV) {
    std::ifstream file(path);
    std::vector<Vertex> outVertices;
    std::vector<GLuint> outIndices;
    std::vector<Texture> texCopy = textures;

    if (!file.is_open()) {
        std::cerr << "Failed to open OBJ file: " << path << "\n";
        return Mesh(outVertices, outIndices, texCopy);
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords;
    std::vector<glm::vec3> normals;
    std::unordered_map<std::string, GLuint> uniqueVertices;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        // analizing .obj format
        if (prefix == "v") {
            glm::vec3 pos;
            iss >> pos.x >> pos.y >> pos.z;
            positions.push_back(pos);
        }
        else if (prefix == "vt") {
            glm::vec2 uv(0.0f);
            iss >> uv.x >> uv.y;
            if (flipV)
                uv.y = 1.0f - uv.y;
            texCoords.push_back(uv);
        }
        else if (prefix == "vn") {
            glm::vec3 norm(0.0f, 1.0f, 0.0f);
            iss >> norm.x >> norm.y >> norm.z;
            normals.push_back(norm);
        }
        else if (prefix == "f") {
            std::vector<GLuint> faceIndices;
            std::string element;

            while (iss >> element) {
                int rawV = 0, rawVt = 0, rawVn = 0;
                parseFaceElement(element, rawV, rawVt, rawVn);

                std::string key = std::to_string(rawV) + "/" + std::to_string(rawVt) + "/" + std::to_string(rawVn);

                auto found = uniqueVertices.find(key);
                if (found != uniqueVertices.end())
                    faceIndices.push_back(found->second);
                else {
                    // Binding all data
                    Vertex vertex{};

                    vertex.Position = positions.empty() ? glm::vec3(0.0f) : positions[resolveIndex(rawV, positions.size())];
                    vertex.Normals = (rawVn != 0 && !normals.empty()) ? normals[resolveIndex(rawVn, normals.size())] : glm::vec3(0.0f, 1.0f, 0.0f);
                    vertex.color = glm::vec3(1.0f, 1.0f, 1.0f);
                    vertex.texUV = (rawVt != 0 && !texCoords.empty()) ? texCoords[resolveIndex(rawVt, texCoords.size())] : glm::vec2(0.0f, 0.0f);

                    GLuint newIndex = static_cast<GLuint>(outVertices.size());
                    outVertices.push_back(vertex);
                    uniqueVertices[key] = newIndex;
                    faceIndices.push_back(newIndex);
                }
            }

            for (size_t i = 1; i + 1 < faceIndices.size(); ++i) {
                outIndices.push_back(faceIndices[0]);
                outIndices.push_back(faceIndices[i]);
                outIndices.push_back(faceIndices[i + 1]);
            }
        }
    }

    std::cout << "[OBJ] path=" << path
        << " verts=" << outVertices.size()
        << " indices=" << outIndices.size() << std::endl;
    if (!outVertices.empty()) {
        glm::vec3 minP = outVertices[0].Position;
        glm::vec3 maxP = outVertices[0].Position;
        for (const auto& v : outVertices) {
            minP = glm::min(minP, v.Position);
            maxP = glm::max(maxP, v.Position);
        }
        std::cout << "[BOUNDS] min=(" << minP.x << ", " << minP.y << ", " << minP.z << ") "
            << "max=(" << maxP.x << ", " << maxP.y << ", " << maxP.z << ")" << std::endl;
    }
    return Mesh(outVertices, outIndices, texCopy);
}

ObjModel::ObjModel(char* path, std::vector<Texture>& textures, bool flipV, const glm::mat4& initialTransform)
    : ObjModelMatrix(initialTransform) {
    meshes.push_back(buildMeshFromOBJ(path, textures, flipV));
}

void ObjModel::SetTransform(const glm::mat4& transform) {
    ObjModelMatrix = transform;
}

// Basic OpenJL object-functions
void ObjModel::Translate(const glm::vec3& offset) {
    ObjModelMatrix = glm::translate(ObjModelMatrix, offset);
}

// In Radians
void ObjModel::Rotate(const float angle, const glm::vec3& axis) {
    ObjModelMatrix = glm::rotate(ObjModelMatrix, angle, axis);
}

void ObjModel::Scale(const glm::vec3& scale) {
    ObjModelMatrix = glm::scale(ObjModelMatrix, scale);
}

glm::mat4& ObjModel::getTransform() {
    return this->ObjModelMatrix;
}

std::vector<Mesh>& ObjModel::getMeshes() {
    return this->meshes;
}

void ObjModel::Draw(Shader& shader, Camera& camera, glm::vec3& lightPos, glm::vec4& lightColor)
{
    shader.Activate();
    GLuint programID = shader.getID();

    glUniformMatrix4fv(glGetUniformLocation(programID, "model"), 1, GL_FALSE, glm::value_ptr(ObjModelMatrix));
    glUniform3f(glGetUniformLocation(programID, "camPos"), camera.getPosition().x, camera.getPosition().y, camera.getPosition().z);
    glUniform3f(glGetUniformLocation(programID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
    glUniform4f(glGetUniformLocation(programID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);

    for (Mesh& mesh : meshes)
        mesh.Draw(shader, camera);
}

void ObjModel::Delete() {
    meshes.clear();
}