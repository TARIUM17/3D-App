#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <fstream>
#include <memory>

bool OpenFileDialogWin(char* outPath, size_t outPathSize, const char* filter) {
	if (!outPath || outPathSize == 0)
		return false;

	char savedWorkDir[MAX_PATH] = {};
	const DWORD gotDir = GetCurrentDirectoryA(MAX_PATH, savedWorkDir);

	char fileBuf[MAX_PATH] = {};
	strncpy_s(fileBuf, sizeof(fileBuf), outPath, _TRUNCATE);

	OPENFILENAMEA ofn = {};
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = nullptr;
	ofn.lpstrFilter = filter;
	ofn.lpstrFile = fileBuf;
	ofn.nMaxFile = MAX_PATH;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

	const BOOL ok = GetOpenFileNameA(&ofn);

	if (gotDir > 0 && gotDir < MAX_PATH)
		SetCurrentDirectoryA(savedWorkDir);

	if (!ok)
		return false;

	strncpy_s(outPath, outPathSize, fileBuf, _TRUNCATE);
	return true;
}

bool FileExistsReadable(const char* path) {
	if (!path || path[0] == '\0')
		return false;
	std::ifstream f(path, std::ios::binary);
	return f.good();
}

bool ReloadAssets(const char* objPath, const char* diffusePath, const char* specularPath, std::vector<Texture>& activeTextures,
	std::unique_ptr<ObjModel>& activeModel, bool flipV = false) {
	if (!FileExistsReadable(objPath)) {
		std::cerr << "[AssetLoader] OBJ not found: " << objPath << "\n";
		return false;
	}
	if (!FileExistsReadable(diffusePath)) {
		std::cerr << "[AssetLoader] Diffuse texture not found: " << diffusePath << "\n";
		return false;
	}
	if (!FileExistsReadable(specularPath)) {
		std::cerr << "[AssetLoader] Specular texture not found: " << specularPath << "\n";
		return false;
	}

	char objCopy[MAX_PATH] = {};
	char diffCopy[MAX_PATH] = {};
	char specCopy[MAX_PATH] = {};
	strncpy_s(objCopy, sizeof(objCopy), objPath, _TRUNCATE);
	strncpy_s(diffCopy, sizeof(diffCopy), diffusePath, _TRUNCATE);
	strncpy_s(specCopy, sizeof(specCopy), specularPath, _TRUNCATE);

	std::vector<Texture> newTextures;
	newTextures.reserve(2);
	newTextures.emplace_back(diffCopy, "diffuse", 0, GL_RGB, GL_UNSIGNED_BYTE, false);
	newTextures.emplace_back(specCopy, "specular", 1, GL_RED, GL_UNSIGNED_BYTE, true);

	auto newModel = std::make_unique<ObjModel>(objCopy, newTextures, flipV);
	if (newModel->getMeshes().empty() || newModel->getMeshes()[0].getVertices().empty()) {
		std::cerr << "[AssetLoader] Loaded OBJ has no vertices, keeping current model.\n";
		return false;
	}

	// До замены activeTextures сохраняем старые ID текстур
	GLuint oldTexIDs[2] = { 0, 0 };
	for (size_t i = 0; i < activeTextures.size() && i < 2; ++i) {
		oldTexIDs[i] = activeTextures[i].getID();
	}

	activeTextures = std::move(newTextures);
	activeModel = std::move(newModel);

	for (int i = 0; i < 2; ++i) {
		if (oldTexIDs[i] != 0) {
			glDeleteTextures(1, &oldTexIDs[i]);
		}
	}

	return true;
}