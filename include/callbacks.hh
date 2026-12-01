#ifndef CALLBACKS_HH
#define CALLBACKS_HH

#include <iostream>

static void error_callback(int error, const char* description)
{
	std::cerr << "Error: " << description << std::endl;
}

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        	glfwSetWindowShouldClose(window, GLFW_TRUE);
	

	if (key == GLFW_KEY_R && action == GLFW_PRESS)
	{
		rotate++;
		glUseProgram(sd.ID);
		glUniform1ui(glGetUniformLocation(sd.ID, "rotate_counter"), rotate);
	}
}

static void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
	{
		m.clicked_left = 1;

		glUseProgram(sd.ID);
		glUniform1ui(glGetUniformLocation(sd.ID, "imouse_clicked_left"), m.clicked_left);
	}

	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
	{
		m.clicked_left = 0;
		
		glUseProgram(sd.ID);
		glUniform1ui(glGetUniformLocation(sd.ID, "imouse_clicked_left"), m.clicked_left);
	}

	if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
	{
		m.clicked_right = 1;

		glUseProgram(sd.ID);
		glUniform1ui(glGetUniformLocation(sd.ID, "imouse_clicked_right"), m.clicked_right);
	}

	if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE)
	{
		m.clicked_right = 0;
		
		glUseProgram(sd.ID);
		glUniform1ui(glGetUniformLocation(sd.ID, "imouse_clicked_right"), m.clicked_right);
	}

}

static void cursor_position_callback(GLFWwindow *window, double xpos, double ypos)
{
	m.xpos = xpos;
	m.ypos = ypos;
}	

void framebuffer_size_callback(GLFWwindow * window, int width, int height)
{
	
	glViewport(0, 0, width, height);

	glUseProgram(sd.ID);
	glUniform2f(glGetUniformLocation(sd.ID, "u_resolution"), (float)width, (float)height);
}

#endif

