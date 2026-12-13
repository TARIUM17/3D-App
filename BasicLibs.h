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
const float BASE_TEST_SCALE = 1.3f;

const float MAX_FAR_DISTANCE = 3000.f;
const float MIN_FAR_DISTANCE = 100.0f;

const float MAX_INTEN_A = 0.01f;
const float MIN_INTEN_A = 0.0f;

const float MAX_INTEN_B = 0.1f;
const float MIN_INTEN_B = 0.0f;

// GUI constants
// Defaults
const float DEFAULT_FAR_PLANE = 1500.0f;

const float DEFAULT_ATTEN_A = 0.0045f;
const float DEFAULT_ATTEN_B = 0.035f;

const float DEFAULT_INNER_CONE = 18.0f;
const float DEFAULT_OUTER_CONE = 25.0f;

const float DEFAULT_DIR_ANGLE = 45.0f;

// Angle borders
const float MIN_DIR_ANGLE = -180.0f;
const float MAX_DIR_ANGLE = 180.0f;

const float MIN_CONE_DEG = 1.0f;

const float MAX_INNER_DEG = 89.0f;
const float MAX_OUTER_DEG = 90.0f;

// layout
const float MAX_LEFT_COLUMN_WIDTH = 1500.0f;
const float MIN_SLIDER_WIDTH = 80.0f;
const int   CAMERA_SHARE_DIV = 3;
const int   LIGHT_SHARE_DIV = 2;



enum LightMode {
    LIGHT_POINT         = 0,
    LIGHT_DIRECTIONAL   = 1,
    LIGHT_SPOT          = 2
};