#include "./../sfmlGraphicsPipeline/include/ShaderProgram.hpp"
#include "./../sfmlGraphicsPipeline/include/FrameRenderable.hpp"
#include "./../sfmlGraphicsPipeline/include/Viewer.hpp"
#include "./../sfmlGraphicsPipeline/include/IndexCubeRenderable.hpp"
#include "./../sfmlGraphicsPipeline/include/CubeRenderable.hpp"
#include "./../sfmlGraphicsPipeline/include/Utils.hpp"
#include <glm/glm.hpp>
#include <memory>

#define SCR_WIDTH 1024
#define SCR_HEIGHT 768

int main( int argc, char* argv[] )
{
	// Stage 1: Create the window and its OpenGL context
    glm::vec4 background_color = glm::vec4(0.8,0.8,0.8,1.0);
	Viewer viewer(SCR_WIDTH, SCR_HEIGHT, background_color);

	// Stage 2: Load resources like shaders, meshes... and make them part of the virtual scene
	// ...
	// Path to the vertex shader glsl code
	std::string vShader = "./../../sfmlGraphicsPipeline/shaders/defaultVertex.glsl";
	// Path to the fragment shader glsl code
	std::string fShader = "./../../sfmlGraphicsPipeline/shaders/defaultFragment.glsl";
	// Compile and link the shaders into a program
	ShaderProgramPtr defaultShader = std::make_shared<ShaderProgram>(vShader, fShader);
	// Add the shader program to the Viewer
	viewer.addShaderProgram(defaultShader);

	FrameRenderablePtr frame = std::make_shared<FrameRenderable>(defaultShader);
	viewer.addRenderable(frame);

	IndexCubeRenderablePtr cube1 = std::make_shared<IndexCubeRenderable>(defaultShader);

	CubeRenderablePtr cube2 = std::make_shared<CubeRenderable>(defaultShader);
	cube2->setModelMatrix(glm::scale(glm::translate(cube2->getModelMatrix(), {0,1,0}),{2,2,1}));
	float x = 3.1415/4;
	cube1->setModelMatrix(getTranslationMatrix(1,0,0)*getRotationMatrix(x,{0,1,0}));
	
	viewer.addRenderable(cube1);
	viewer.addRenderable(cube2);


	// Stage 3: Our program loop
	while( viewer.isRunning() )
	{
	    viewer.handleEvent(); 	// user interactivity (keyboard/mouse)
	    viewer.draw();		// rasterization (write in framebuffer)
	    viewer.display();		// refresh window
	}
	
	return EXIT_SUCCESS;
}

