#include <Viewer.hpp>
#include <ShaderProgram.hpp>
#include <CylinderMeshRenderable.hpp>
#include <MeshRenderable.hpp>
#include <FrameRenderable.hpp>
#include <MeshRenderable.hpp>

void initialize_scene( Viewer& viewer )
{
    // Create a shader program
	ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");

    // Add the shader program to the viewer
    viewer.addShaderProgram( flatShader );

	// Create a cylinder
    bool indexed = false; // indexed version already implemented
    unsigned int slices = 20u; // number of slices
    bool vertex_normals = true; // use vertex normals ? else triangle normals
    // See CylinderMeshRenderable.cpp 
    CylinderMeshRenderablePtr cylinder = std::make_shared<CylinderMeshRenderable>(flatShader, indexed, slices, vertex_normals);

    cylinder->setModelMatrix(getTranslationMatrix(-5,0,0));
    // Add the cylinder to the viewer
    viewer.addRenderable(cylinder);
    
    // // Create suzanne
    // const std::string suzanne_path = "../../sfmlGraphicsPipeline/meshes/suzanne.obj";
    // MeshRenderablePtr suzanne = std::make_shared<MeshRenderable>(flatShader, suzanne_path);
    // suzanne->setModelMatrix(getTranslationMatrix(5,0,0));
    // // Add suzanne to the viewer
    // viewer.addRenderable(suzanne);

    // const std::string cat_path = "../../sfmlGraphicsPipeline/meshes/cat.obj";
    // MeshRenderablePtr cat = std::make_shared<MeshRenderable>(flatShader, cat_path);
    // cat->setModelMatrix(getTranslationMatrix(0,3.2,-2)*getScaleMatrix(0.5));
    // // Add cat to the viewer
    // viewer.addRenderable(cat);

    // const std::string pillar_path = "../../sfmlGraphicsPipeline/meshes/pillar.obj";
    // MeshRenderablePtr pillar = std::make_shared<MeshRenderable>(flatShader, pillar_path);
    // pillar->setModelMatrix(getTranslationMatrix(0,0,-2)*getRotationMatrix(M_PI/2,{0,0,1.0}));
    // // Add pillar to the viewer
    // viewer.addRenderable(pillar);

    // const std::string bunny_path = "../../sfmlGraphicsPipeline/meshes/bunny.obj";
    // MeshRenderablePtr bunny = std::make_shared<MeshRenderable>(flatShader, bunny_path);
    // bunny->setModelMatrix(getTranslationMatrix(0.8,3.38,-2)*getScaleMatrix(0.5));
    // // Add cat to the viewer
    // viewer.addRenderable(bunny);

    // const std::string jelly_path = "Meduse.obj";
    // MeshRenderablePtr jelly = std::make_shared<MeshRenderable>(flatShader, jelly_path);
    // jelly->setModelMatrix(getTranslationMatrix(-3,0,0));
    // // Add cat to the viewer
    // viewer.addRenderable(jelly);
}

int main() 
{
    glm::vec4 background_color(0.8,0.8,0.8,1);
	Viewer viewer(1280,720, background_color);
	initialize_scene(viewer);

	while( viewer.isRunning() )
	{
		viewer.handleEvent();
		viewer.animate();
		viewer.draw();
		viewer.display();
	}	

	return EXIT_SUCCESS;
}