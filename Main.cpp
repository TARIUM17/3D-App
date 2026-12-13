#include "Obj Model.h"

//========================================================================//
// TEST PLANE INFO
//========================================================================//
Vertex vertices[] = {
	// Positions          // Normals            // Texture Coords
	Vertex{glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(0.0f, 0.0f)},
	Vertex{glm::vec3(-1.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(0.0f, 1.0f)},
	Vertex{glm::vec3(1.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(1.0f, 1.0f)},
	Vertex{glm::vec3(1.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(1.0f, 0.0f)}
};

GLuint indices[]{
	0, 1, 2,
	0, 2, 3,
};

//========================================================================//
// LIGHT OBJECT INFO
//========================================================================//
Vertex lightVertices[] = {
	Vertex{glm::vec3(-0.1f, -0.1f,  0.1f)}, // 0
	Vertex{glm::vec3(-0.1f, -0.1f, -0.1f)}, // 1
	Vertex{glm::vec3( 0.1f, -0.1f, -0.1f)}, // 2
	Vertex{glm::vec3( 0.1f, -0.1f,  0.1f)}, // 3
	Vertex{glm::vec3(-0.1f,  0.1f,  0.1f)}, // 4
	Vertex{glm::vec3(-0.1f,  0.1f, -0.1f)}, // 5
	Vertex{glm::vec3( 0.1f,  0.1f, -0.1f)}, // 6
	Vertex{glm::vec3( 0.1f,  0.1f,  0.1f)}  // 7
};

GLuint lightIndices[] = {
0, 1, 2,  2, 3, 0, // front
1, 5, 6,  6, 2, 1, // right
5, 4, 7,  7, 6, 5, // back
4, 0, 3,  3, 7, 4, // left
4, 5, 1,  1, 0, 4, // bottom
3, 2, 6,  6, 7, 3  // up
};

unsigned int width = 800;
unsigned int height = 800;
unsigned int  renderMode = 1;

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (action == GLFW_PRESS) {
		switch (key) {
		case GLFW_KEY_1: renderMode = 1; break; // Edges
		case GLFW_KEY_2: renderMode = 2; break; // Vertices
		case GLFW_KEY_3: renderMode = 3; break; // Regular
		}
	}
}

void main() {
	//initialization of GLFW
	if (!glfwInit())
		exit(EXIT_FAILURE);


	//point out to use OpenGL 3.x
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	//using CORE meaning we using only modern functions of OpenGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	//creating and checking window state
	GLFWwindow* window = glfwCreateWindow(width, height, "3D_Test", NULL, NULL);
	if (!window) {
		std::cout << "== Failing creating window ==";
		glfwTerminate();
		exit(EXIT_FAILURE);
	}
	glfwMakeContextCurrent(window);  //select window

	if(!gladLoadGL())    //Load OpneGL fiunctions using GLAD (for configuring links)
	{
		std::cout << "== Failed to initialize GLAD ==";
		glfwDestroyWindow(window);
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	//specify viewport window (from 0,0 to 800,800)
	glViewport(0, 0, width, height);
	glEnable(GL_DEPTH_TEST);

	Texture textures[] = {
		// Texture set
		Texture("./Texture sets/Shooes/Lora's_boots_lambert1_BaseColor.png", "diffuse", 0, GL_RGB, GL_UNSIGNED_BYTE),

		// Roughness (Specular) map
		Texture("./Texture sets/Shooes/Lora's_boots_lambert1_Roughness.png", "specular", 1, GL_RED, GL_UNSIGNED_BYTE)
	};

	Shader shaderProgram("default.vert", "default.frag");
	std::vector <Texture> texs(textures, textures + sizeof(textures) / sizeof(Texture));
	ObjModel model("./Models/ObjTestFormat3.obj", texs);
	/*model.Scale(glm::vec3(1.0f));
	model.Translate(glm::vec3(0.0f, 0.2f, 0.0f));*/
	//========================================================================//
	// LIGHT VAO
	//========================================================================//

	Shader lightShader("light.vert", "light.frag");
	std::vector <Vertex> lightVerts(lightVertices, lightVertices + sizeof(lightVertices) / sizeof(Vertex));
	std::vector <GLuint> lightInds(lightIndices, lightIndices + sizeof(lightIndices) / sizeof(GLint));
	Mesh light(lightVerts, lightInds, texs);
	
	glm::vec4 lightColor(1.0f, 1.0f, 1.0f, 1.0f);
	glm::vec3 lightPos(BASE_TEST_SCALE);

	//========================================================================//
	// CAMERA
	//========================================================================//

	Camera camera(width, height, glm::vec3(0.0f, 0.0f, MAX_FAR_DISTANCE));

	//========================================================================//
	// WINDOW
	//========================================================================//
	glfwSetWindowUserPointer(window, &camera);
	glfwSetScrollCallback(window, Camera::ScrollCallback);

	//========================================================================//
	// LIGHT OBJECT
	//========================================================================//
	glm::mat4 lightObject(1.0f);
	
	lightObject = glm::translate(lightObject, lightPos);
	lightObject = glm::scale(lightObject, glm::vec3(1.3f));

	lightShader.Activate();

	glUniformMatrix4fv(glGetUniformLocation(lightShader.getID(), "model"), 1, GL_FALSE, glm::value_ptr(lightObject));
	glUniform4f(glGetUniformLocation(lightShader.getID(), "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);

	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		glfwSetKeyCallback(window, keyCallback);
		// 
		if (renderMode == 1) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
		else if (renderMode == 2) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		}
		else {
			glPointSize(6.0f);
			glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
		}

		// Recalculate viewport size
		int currWindowWidth, currWindowHeight;
		glfwGetFramebufferSize(window, &currWindowWidth, &currWindowHeight);
		if (currWindowWidth > 0 && currWindowHeight > 0) {
			// Changing viewport
			glViewport(0, 0, currWindowWidth, currWindowHeight);
			// Changing camera settings
			unsigned int newCamWidth = static_cast<unsigned int>(currWindowWidth);
			unsigned int newCamHeight = static_cast<unsigned int>(currWindowHeight);
			camera.SetViewportSize(newCamWidth, newCamHeight);
		}

		camera.UpdateMatrix(45.0f, 0.01f, MAX_FAR_DISTANCE);
		camera.Inputs(window);

		model.Draw(shaderProgram, camera, lightPos, lightColor);
		light.Draw(lightShader, camera);

		glfwSwapBuffers(window);
		glfwPollEvents();  //All "poll" events with window (such as window resizing and etc.)
	}
	shaderProgram.Delete();
	lightShader.Delete();
	//closing window and deleting
	glfwDestroyWindow(window);
	glfwTerminate();
}