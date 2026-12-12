#include "Mesh.h"

Vertex vertices[] = {
	// Positions          // Normals            // Texture Coords
	Vertex{glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(0.0f, 0.0f)},
	Vertex{glm::vec3(-1.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(0.0f, 1.0f)},
	Vertex{glm::vec3(1.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(1.0f, 1.0f)},
	Vertex{glm::vec3(1.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(1.0f, 0.0f)}
};

GLuint indices[]{
	//bottom
	0, 1, 2,
	0, 2, 3,
	//sides
	//4, 5, 6,
	//7, 8, 9,
	//10, 11, 12,
	//13, 14, 15
};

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
		Texture("./Texture sets/wall-2-blackforest-DIFFUSE.png", "diffuse", 0, GL_RGB, GL_UNSIGNED_BYTE),

		// Roughness (Specular) map
		Texture("./Texture sets/wall-2-blackforest-DISP.png", "specular", 1, GL_RED, GL_UNSIGNED_BYTE)
	};

	Shader shaderProgram("default.vert", "default.frag");
	std::vector <Vertex> verts(vertices, vertices + sizeof(vertices) / sizeof(Vertex));
	std::vector <GLuint> inds(indices, indices + sizeof(indices) / sizeof(GLint));
	std::vector <Texture> texs(textures, textures + sizeof(textures) / sizeof(Texture));
	Mesh floor(verts, inds, texs);

	//========================================================================//
	// LIGHT VAO
	//========================================================================//

	Shader lightShader("light.vert", "light.frag");
	std::vector <Vertex> lightVerts(lightVertices, lightVertices + sizeof(lightVertices) / sizeof(Vertex));
	std::vector <GLuint> lightInds(lightIndices, lightIndices + sizeof(lightIndices) / sizeof(GLint));
	Mesh light(lightVerts, lightInds, texs);
	
	glm::vec4 lightColor(1.0f, 1.0f, 1.0f, 1.0f);
	glm::vec3 lightPos(1.3f);

	//========================================================================//
	// CAMERA
	//========================================================================//

	Camera camera(width, height, glm::vec3(0.0f, 0.0f, 12.0f));

	//========================================================================//
	// WINDOW
	//========================================================================//
	glfwSetWindowUserPointer(window, &camera);
	glfwSetScrollCallback(window, Camera::ScrollCallback);

	glm::mat4 model(1.0f);
	model = glm::scale(model, glm::vec3(1.2f));

	shaderProgram.Activate();

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.getID(), "model"), 1, GL_FALSE, glm::value_ptr(model));
	glUniform3f(glGetUniformLocation(shaderProgram.getID(), "lightPos"), lightPos.x, lightPos.y, lightPos.z);
	glUniform4f(glGetUniformLocation(shaderProgram.getID(), "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);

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
		
		camera.UpdateMatrix(45.0f, 0.01f, 100.0f);
		camera.Inputs(window);

		floor.Draw(shaderProgram, camera);
		glUniform3f(glGetUniformLocation(shaderProgram.getID(), "camPos"), camera.getPosition().x, camera.getPosition().y, camera.getPosition().z);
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