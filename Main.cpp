#include "Obj Model.h"
#include "LoadFunction.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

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

// Anonymous namespace
namespace {
	float farPlane = DEFAULT_FAR_PLANE;
	float attenA = DEFAULT_ATTEN_A;
	float attenB = DEFAULT_ATTEN_B;
	float dirAngleDeg = DEFAULT_DIR_ANGLE;
	float innerConeDeg = DEFAULT_INNER_CONE;
	float outerConeDeg = DEFAULT_OUTER_CONE;
	int   lightType = LIGHT_POINT;
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (action == GLFW_PRESS) {
		switch (key) {
		case GLFW_KEY_1: renderMode = 1; break; // Edges
		case GLFW_KEY_2: renderMode = 2; break; // Vertices
		case GLFW_KEY_3: renderMode = 3; break; // Regular
		}
	}
}

float CalcStackedSliderWidth(float columnWidth, const char* label) {
	const float innerSpacing = ImGui::GetStyle().ItemInnerSpacing.x;
	const float labelWidth = ImGui::CalcTextSize(label).x;
	const float rawWidth = columnWidth - labelWidth - innerSpacing;

	if (rawWidth <= 0.0f)
		return (columnWidth > 0.0f) ? columnWidth : MIN_SLIDER_WIDTH;

	return (rawWidth < MIN_SLIDER_WIDTH) ? MIN_SLIDER_WIDTH : rawWidth;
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

	char objPathBuf[MAX_PATH] = "./Models/ObjTestFormat3.obj";
	char diffusePathBuf[MAX_PATH] = "./Texture sets/Shooes/Lora's_boots_lambert1_BaseColor.png";
	char specularPathBuf[MAX_PATH] = "./Texture sets/Shooes/Lora's_boots_lambert1_Roughness.png";

	Texture textures[] = {
		// Texture set
		Texture(diffusePathBuf, "diffuse", 0, GL_RGB, GL_UNSIGNED_BYTE, false),

		// Roughness (Specular) map
		Texture(specularPathBuf, "specular", 1, GL_RED, GL_UNSIGNED_BYTE, true)
	};

	Shader shaderProgram("default.vert", "default.frag");
	std::vector <Texture> texs(textures, textures + sizeof(textures) / sizeof(Texture));
	auto model = std::make_unique<ObjModel>(objPathBuf, texs);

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

	float initCameraPosZ = 15.0f;
	Camera camera(width, height, glm::vec3(0.0f, 0.0f, initCameraPosZ));

	//========================================================================//
	// WINDOW
	//========================================================================//
	glfwSetWindowUserPointer(window, &camera);
	glfwSetScrollCallback(window, Camera::ScrollCallback);
	glfwSetKeyCallback(window, keyCallback);

	//========================================================================//
	// LIGHT OBJECT
	//========================================================================//
	glm::mat4 lightObject(1.0f);
	
	lightObject = glm::translate(lightObject, lightPos);
	lightObject = glm::scale(lightObject, glm::vec3(1.3f));

	lightShader.Activate();

	glUniformMatrix4fv(glGetUniformLocation(lightShader.getID(), "model"), 1, GL_FALSE, glm::value_ptr(lightObject));
	glUniform4f(glGetUniformLocation(lightShader.getID(), "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);

	//========================================================================//
	// GUI
	//========================================================================//

	// GUI initialization
	// Checking the version of .cpp and core
	IMGUI_CHECKVERSION();
	//Creating states, settings, font contexts
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	ImGui::StyleColorsDark();

	// Conectin backend GLFW and render core
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	while (!glfwWindowShouldClose(window))
	{
		// New frame for every part
		ImGui_ImplOpenGL3_NewFrame();	// For OpenGL
		ImGui_ImplGlfw_NewFrame();		// For GLFW
		ImGui::NewFrame();				// For ImGui
		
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

		// Setting position
		ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(static_cast<float>(currWindowWidth), 0.0f), ImGuiCond_Always);

		ImGuiWindowFlags panelFlags =
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoCollapse |
			ImGuiWindowFlags_NoTitleBar;

		// Tool panel
		ImGui::Begin("TopPanel", nullptr, panelFlags);
		
		const char* lightItems[] = { "Point", "Directional", "Spot" };
		const int lightItemCount = IM_ARRAYSIZE(lightItems);

		float spacingX = ImGui::GetStyle().ItemSpacing.x;
		const float innerSpacingX = ImGui::GetStyle().ItemInnerSpacing.x;
		const float radioIndicatorW = ImGui::GetFrameHeight();
		
		float rightColumnWidth = 0.0f;
		for (int i = 0; i < lightItemCount; ++i) {
			const float itemW = radioIndicatorW + innerSpacingX + ImGui::CalcTextSize(lightItems[i]).x;
			if (itemW > rightColumnWidth)
				rightColumnWidth = itemW;
		}

		// Calculate availeble place for sliders
		const float availWidth = ImGui::GetContentRegionAvail().x;
		const float rawLeftColumnWidth = (availWidth > rightColumnWidth + spacingX) ? (availWidth - rightColumnWidth - spacingX) : availWidth;
		const float leftColumnWidth = (rawLeftColumnWidth > MAX_LEFT_COLUMN_WIDTH) ? MAX_LEFT_COLUMN_WIDTH : rawLeftColumnWidth;

		// Slider group
		ImGui::BeginGroup();
		ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + leftColumnWidth);

		const float farPlaneW = CalcStackedSliderWidth(leftColumnWidth, "Far Plane");
		ImGui::SetNextItemWidth(farPlaneW);
		ImGui::SliderFloat("Far Plane", &farPlane, MIN_FAR_DISTANCE, MAX_FAR_DISTANCE, "%.1f");

		if (lightType == LIGHT_POINT) {
			const float attenAW = CalcStackedSliderWidth(leftColumnWidth, "Atten A");
			ImGui::SetNextItemWidth(attenAW);
			ImGui::SliderFloat("Atten A", &attenA, MIN_INTEN_A, MAX_INTEN_A, "%.6f", ImGuiSliderFlags_Logarithmic);

			const float attenBW = CalcStackedSliderWidth(leftColumnWidth, "Atten B");
			ImGui::SetNextItemWidth(attenBW);
			ImGui::SliderFloat("Atten B", &attenB, MIN_INTEN_B, MAX_INTEN_B, "%.5f", ImGuiSliderFlags_Logarithmic);
		}
		else if (lightType == LIGHT_DIRECTIONAL) {
			const float dirW = CalcStackedSliderWidth(leftColumnWidth, "Dir Angle");
			ImGui::SetNextItemWidth(dirW);
			ImGui::SliderFloat("Dir Angle", &dirAngleDeg, MIN_DIR_ANGLE, MAX_DIR_ANGLE, "%.1f deg");
		}
		else if (lightType == LIGHT_SPOT) {
			const float innerW = CalcStackedSliderWidth(leftColumnWidth, "Inner Cone");
			ImGui::SetNextItemWidth(innerW);
			ImGui::SliderFloat("Inner Cone", &innerConeDeg, MIN_CONE_DEG, MAX_INNER_DEG, "%.1f deg");

			const float outerW = CalcStackedSliderWidth(leftColumnWidth, "Outer Cone");
			ImGui::SetNextItemWidth(outerW);
			ImGui::SliderFloat("Outer Cone", &outerConeDeg, MIN_CONE_DEG, MAX_OUTER_DEG, "%.1f deg");

			if (outerConeDeg < innerConeDeg)
				outerConeDeg = innerConeDeg;
		}

		ImGui::PopTextWrapPos();
		ImGui::EndGroup();

		const float rightEdgeX = ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x - rightColumnWidth;
		if (rightEdgeX > ImGui::GetStyle().WindowPadding.x) {
			ImGui::SameLine();
			ImGui::SetCursorPosX(rightEdgeX);
		}

		ImGui::BeginGroup();
		for (int i = 0; i < lightItemCount; ++i)
			ImGui::RadioButton(lightItems[i], &lightType, i);

		ImGui::EndGroup();

		ImGui::End();

		// Loader
		float cursorPosHeight = 120.0f;
		float cursorPosSize = 420.0f;
		ImGui::SetNextWindowPos(ImVec2(12.0f, cursorPosHeight), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(cursorPosSize, 0.0f), ImGuiCond_FirstUseEver);
		ImGui::Begin("Asset Loader");

		spacingX = ImGui::GetStyle().ItemSpacing.x;
		float framePaddingX = ImGui::GetStyle().FramePadding.x * 2.0f;

		// —читаем ширину под самое длинное название кнопки Browse, чтобы пол€ выровн€лись ровно
		const char* browseLabels[] = { "Browse OBJ", "Browse Diffuse", "Browse Specular" };
		float maxBrowseBtnW = 0.0f;
		for (int i = 0; i < IM_ARRAYSIZE(browseLabels); ++i) {
			float btnW = ImGui::CalcTextSize(browseLabels[i]).x + framePaddingX;
			if (btnW > maxBrowseBtnW)
				maxBrowseBtnW = btnW;
		}

		float availW = ImGui::GetContentRegionAvail().x;
		float inputW = (availW > maxBrowseBtnW + spacingX) ? (availW - maxBrowseBtnW - spacingX) : cursorPosHeight;

		ImGui::SetNextItemWidth(inputW);
		ImGui::InputText("##ObjPath", objPathBuf, IM_ARRAYSIZE(objPathBuf));
		ImGui::SameLine();
		if (ImGui::Button("Browse OBJ")) {
			OpenFileDialogWin(objPathBuf, IM_ARRAYSIZE(objPathBuf), "OBJ Models (*.obj)\0*.obj\0All Files (*.*)\0*.*\0");
		}

		ImGui::SetNextItemWidth(inputW);
		ImGui::InputText("##DiffusePath", diffusePathBuf, IM_ARRAYSIZE(diffusePathBuf));
		ImGui::SameLine();
		if (ImGui::Button("Browse Diffuse")) {
			OpenFileDialogWin(diffusePathBuf, IM_ARRAYSIZE(diffusePathBuf), "Images (*.png;*.jpg;*.jpeg)\0*.png;*.jpg;*.jpeg\0All Files (*.*)\0*.*\0");
		}

		ImGui::SetNextItemWidth(inputW);
		ImGui::InputText("##SpecularPath", specularPathBuf, IM_ARRAYSIZE(specularPathBuf));
		ImGui::SameLine();
		if (ImGui::Button("Browse Specular")) {
			OpenFileDialogWin(specularPathBuf, IM_ARRAYSIZE(specularPathBuf), "Images (*.png;*.jpg;*.jpeg)\0*.png;*.jpg;*.jpeg\0All Files (*.*)\0*.*\0");
		}

		if (ImGui::Button("Apply Assets")) {
			ReloadAssets(objPathBuf, diffusePathBuf, specularPathBuf, texs, model, false);
		}

		ImGui::End();

		// Camera update
		camera.UpdateMatrix(45.0f, 0.1f, farPlane);
		if (!io.WantCaptureMouse)
			camera.Inputs(window);
		
		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		shaderProgram.Activate();
		camera.Matrix(shaderProgram, "camMatrix");
		float cosInner = glm::cos(glm::radians(innerConeDeg));
		float cosOuter = glm::cos(glm::radians(outerConeDeg));
		float dirRad = glm::radians(dirAngleDeg);

		glUniform1i(glGetUniformLocation(shaderProgram.getID(), "lightType"), lightType);
		glUniform1f(glGetUniformLocation(shaderProgram.getID(), "attenA"), attenA);
		glUniform1f(glGetUniformLocation(shaderProgram.getID(), "attenB"), attenB);
		glUniform1f(glGetUniformLocation(shaderProgram.getID(), "dirAngle"), dirRad);
		glUniform1f(glGetUniformLocation(shaderProgram.getID(), "innerCone"), cosInner);
		glUniform1f(glGetUniformLocation(shaderProgram.getID(), "outerCone"), cosOuter);
		
		// Changing render mode based on keybinds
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

		model->Draw(shaderProgram, camera, lightPos, lightColor);
		light.Draw(lightShader, camera);

		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();  // All "poll" events with window (such as window resizing and etc.)
	}
	// Clearing shader
	shaderProgram.Delete();
	lightShader.Delete();
	
	// Clearing GIU
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	// Closing and clearing main window
	glfwDestroyWindow(window);
	glfwTerminate();
}