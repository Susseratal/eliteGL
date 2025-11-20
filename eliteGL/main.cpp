#include <windows.h>
#include <iostream>
#include <string>
#include <fstream>
#include <libloaderapi.h>

#include "resource.h"
#include "Shader.h"

#include "Glad/glad.h"
#include "GLFW/glfw3.h"

const unsigned int winWidth = 1280;
const unsigned int winHeight = 720;

void FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void ProcessInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) { glfwSetWindowShouldClose(window, true); }
}

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(winWidth, winHeight, "Elite", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to initialise OpenGL window\n";
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialise GLAD\n";
		return -1;
	}

	HGLOBAL vertexShader = LoadResource(NULL, FindResource(NULL, MAKEINTRESOURCE(103), MAKEINTRESOURCE(103)));
	HGLOBAL fragmentShader = LoadResource(NULL, FindResource(NULL, MAKEINTRESOURCE(103), MAKEINTRESOURCE(103)));
	// check  these things are non-null
	// then actually get their address rather than an arbitrary handle
	Shader triangleShader(vertexShader, fragmentShader);

	/* xyz format */
	/// CONSTRUCT A TRIANGLE
	float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.0f, 0.5f, 0.0f
	};

	glViewport(0, 0, winWidth, winHeight);

	/// CREATE A DRAW BUFFER
	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	/// POSITION ATTRIBUTE
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	/// COLOUR ATTRIBUTE
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	while (!glfwWindowShouldClose(window)) {
		/// INPUT PROCESSING
		ProcessInput(window);

		/// RENDERING 
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		triangleShader.Use();
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		/// CHECK AND CALL EVENTS AND SWAP BUFFERS
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}