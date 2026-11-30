#include <Viewer.hpp>
#include <ShaderProgram.hpp>



int main() 
{
	Viewer viewer(1280,720, glm::vec4(0.8, 0.8, 0.8, 1.0));
	//initialize_scene(viewer);

	while( viewer.isRunning() )
	{
		viewer.handleEvent();
		viewer.animate();
		viewer.draw();
		viewer.display();
	}	

	return EXIT_SUCCESS;
}