#pragma once
#define GLM_ENABLE_EXPERIMENTAL
//директива #error: "GLM: GLM_GTX_rotate_vector is an experimental extension and may change in the future. Use #define GLM_ENABLE_EXPERIMENTAL before including it, if you really want to use it."
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stb/stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Experimental 
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <cerrno>
#include <system_error>
#include <unordered_map>

// Constants
const float MAX_FAR_DISTANCE = 1000.0f;
const float BASE_TEST_SCALE = 1.3f;