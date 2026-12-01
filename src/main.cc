#include <cstdint>
#include <string>

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shaders.hh"

#include "mouse.hh"
#include "callbacks.hh"

GLuint VAO, VBO1, VBO2, EBO; 
unsigned int image;

float vert[] = {
	-1.0f, -1.0f, // bottom left
	1.0f,  1.0f, // top right
	1.0f, -1.0f, // bottom right
	-1.0f,  1.0f, // top left
};

float coords[] = {

	0.0f, 0.0f,
	1.0f, 1.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
};

unsigned int indices[] = {
	0, 3, 1,
	1, 2, 0

};

void cleanup(GLFWwindow *window)
{

	glfwDestroyWindow(window);

	glDeleteVertexArrays(1, &VAO);

	glDeleteBuffers(1, &VBO1);


}

glm::vec3 background = { 153.0f / 255.0f, 178.0f / 255.0f, 30.0f / 255.0f };

void load_image(const char *filename, unsigned int *image)
{

	glGenTextures(1, image);
	glBindTexture(GL_TEXTURE_2D, *image);

	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_set_flip_vertically_on_load(true); // tell stb_image.h to flip loaded texture's on the y-axis.
						// load and generate the texture
	int width, height, nrChannels;
	unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cerr << "Failed to load texture"<< std::endl;
	}

	stbi_image_free(data);
}

int init()
{
	GLFWwindow* window;

	glfwSetErrorCallback(error_callback);

	if (!glfwInit())
		return -1;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	window = glfwCreateWindow(1680, 960, "TDE - v0.0.1", NULL, NULL);

	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());

	if(!mode)
	{
		std::cerr <<  "Error with window mode" << std::endl;
		
		return -1;
	}



	//Keyboard
	glfwSetKeyCallback(window, key_callback);

	//Mouse
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

	//Screen
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


	glfwMakeContextCurrent(window);

	if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return -1;

	glfwSwapInterval(1);

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	int fb_width, fb_height;

	glfwGetFramebufferSize(window, &fb_width, &fb_height);

	glViewport(0, 0, fb_width, fb_height);

	Shader startShader("../shaders/vert.glsl", "../shaders/frag.glsl");

	sd.ID = startShader.ID;	
	
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO1);
	glGenBuffers(1, &VBO2);

	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, VBO1);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vert), vert, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	glBindBuffer(GL_ARRAY_BUFFER, VBO2);
	glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_DYNAMIC_DRAW);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);

	startShader.use();

	glm::vec4 u_color = { 0.3f, 0.7f, 0.2f, 1.0f };

	startShader.setVec4("u_color", u_color);	

	std::string filename = "../assets/example.png";

	load_image(filename.c_str(), &image);	
	glm::vec2 framebuffer = glm::vec2((float)fb_width, (float)fb_height);
	startShader.setVec2("u_resolution", framebuffer);

	float u_time;
	double last_print = 0.0f;

	float last_time = 0.0f, current, delta;
	while (!glfwWindowShouldClose(window))
	{
		current = glfwGetTime();
		delta = current - last_time;
		last_time = current;


		glfwGetCursorPos(window, &m.xpos, &m.ypos);
		u_time = glfwGetTime();

		startShader.setFloat("u_time", u_time);	
		

		// render
		// ------

		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		startShader.use();
		glBindVertexArray(VAO);

		glBindTexture(GL_TEXTURE_2D, image);

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	cleanup(window);


	glfwTerminate();
	return -1;
}

int main(int argc, char *argv[])
{

	init();
	return 0;
}

