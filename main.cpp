#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "shaderClass.h"
#include "Texture.h"


int main() {
	// Initialize GLFW
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW\n";
		return -1;
	}

	// Request OpenGL 3.3 Core profile
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	float vertices[] = {
		-0.5f,  -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,// top right
		-0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,// bottom right
		0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,// top left
		0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f  // bottom left
	};

	unsigned int indices[] = {
		0, 2, 1, // first triangle
		0, 3, 2
	};
	// Create window
	GLFWwindow * window = glfwCreateWindow(800, 800, "OpenGL Base", nullptr, nullptr);
	if(!window) {
		std::cerr << "Failed to create GLFW window\n";
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	// Load OpenGL functions using GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "failed to initialize GLAD\n";
		return -1;
	}

	//check the openGL version actually recieved 
	std::string version = (const char*)glGetString(GL_VERSION);
	std::cout << "OpenGL Version: " << version << "\n";

	int minor, major;
	glGetIntegerv(GL_MAJOR_VERSION, &major);
	glGetIntegerv(GL_MINOR_VERSION, &minor);

	if (major <3 || (major ==3 && minor < 3)) {
		std::cerr << "OpenGL 3.3+ required. Your version: " 
			<< major << "." << minor << "\n";
		return -1;
	}

	glViewport(0, 0, 800, 800);

	Shader shaderProgram("shaders/default.vert", "shaders/default.frag");

	VAO VAO1;
	VAO1.Bind();

	VBO VBO1(vertices, sizeof(vertices));
	EBO EBO1(indices, sizeof(indices));

	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0); // position attribute
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float))); // color attribute
	VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float))); // texture coord attribute


	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();

	Texture texture1("textures/images.jpeg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
	texture1.texUnit(shaderProgram, "uTexture", 0);


	// main loop (empty window)
	while(!glfwWindowShouldClose(window)) {
		glClearColor(0.2f, 0.3f, 0.3f, 0.5f);
		glClear(GL_COLOR_BUFFER_BIT);

		float t = glfwGetTime();
		float x = sin(t) * 0.5f;   // oscillates between -0.5 and +0.5
		float y = cos(t) * 0.5f;

		glm::mat4 translation = glm::translate(
			glm::mat4(0.5f),
			glm::vec3(x, y, 0.0f)
		);

		glm::mat4 rotationMatrix = glm::rotate(
			glm::mat4(0.1f),
			t,
			glm::vec3(1.0f, 1.0f, 1.0f) // axis (Z)
		);

		shaderProgram.Activate();

		GLint modelLoc = glGetUniformLocation(shaderProgram.ID, "uRotation");
		if (modelLoc == -1) {
			std::cout << "Uniform not found!" << std::endl;	
		}
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(translation * rotationMatrix));

		texture1.Bind();
		VAO1.Bind();

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();

	}

	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	texture1.Delete();
	shaderProgram.Delete();

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
