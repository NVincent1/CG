#include "Utils.hpp"
#include <Viewer.hpp>
#include <ShaderProgram.hpp>
#include <FrameRenderable.hpp>
#include <HierarchicalRenderable.hpp>
#include <CylinderMeshRenderable.hpp>
#include <MeshRenderable.hpp>
#include <SphereMeshRenderable.hpp>
#include <vector>



HierarchicalRenderablePtr create_branch(ShaderProgramPtr shader, float len) {
	// Create renderables
	std::shared_ptr<CylinderMeshRenderable> root = std::make_shared<CylinderMeshRenderable>( shader, false, 20 , true) ;
	std::shared_ptr<SphereMeshRenderable> child1 = std::make_shared<SphereMeshRenderable>( shader, true) ;
	std::shared_ptr<SphereMeshRenderable> child2 = std::make_shared<SphereMeshRenderable>( shader, true) ;
	// For each element of the hierarchy ,
	// Set local transform and global transform
	glm::mat4 rootLocalTransform = getScaleMatrix(0.1)*glm::mat4({1,0,0,0},{0,1,0,0},{0,0,10*len,0},{0,0,0,1});
	root->setLocalTransform ( rootLocalTransform ) ;
	glm :: mat4 child1LocalTransform = getTranslationMatrix(0,0,len)*getScaleMatrix(0.1);
	child1->setLocalTransform ( child1LocalTransform ) ;
	// Define parent / children relationships
	HierarchicalRenderable :: addChild ( root , child1 ) ;
	glm :: mat4 child2LocalTransform = getTranslationMatrix(0,0,0)*getScaleMatrix(0.1);
	child2->setLocalTransform ( child2LocalTransform ) ;
	// Define parent / children relationships
	HierarchicalRenderable :: addChild ( root , child2 ) ;
	return root;
}

HierarchicalRenderablePtr tentacle(ShaderProgramPtr shader, std::vector<float> len) {
	HierarchicalRenderablePtr root = create_branch(shader, len[0]);
	HierarchicalRenderablePtr cur = root;
	for (int i = 1 ; i < len.size(); i++) {
		HierarchicalRenderablePtr next = create_branch(shader,len[i]);
		next->setGlobalTransform(getTranslationMatrix(0,0,len[i-1])*next->getGlobalTransform());
		HierarchicalRenderable::addChild(cur, next);
		cur = next;
	}
	root->setGlobalTransform(getRotationMatrix(M_PI/2,1,0,0));
	return root;
}

void animate(HierarchicalRenderablePtr tentacle, int t, float speed, float amplitude, std::vector<float> offset) {
	HierarchicalRenderablePtr cur = tentacle;
	cur->setGlobalTransform(getRotationMatrix(amplitude*(sin(t*speed+offset[0])-sin((t-1)*speed+offset[0])),{0,0,1})*cur->getGlobalTransform());
	for (int i = 1 ; i < offset.size(); i++) {
		cur = cur->getChildren()[2];
		cur->setGlobalTransform(cur->getGlobalTransform()*getRotationMatrix(amplitude*(sin(t*speed+offset[i])-sin((t-1)*speed+offset[i])),{0,1,0}));
	}
}

HierarchicalRenderablePtr initialize_scene2( Viewer& viewer, std::vector<float> len)
{
	ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");

	viewer.addShaderProgram( flatShader );
	
	//Frame
	FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
	viewer.addRenderable(frame);
	HierarchicalRenderablePtr root = tentacle(flatShader, len);

	// Add the root of the hierarchy to the viewer
	viewer.addRenderable ( root ) ;
	return root;
}

HierarchicalRenderablePtr initialize_scene( Viewer& viewer )
{
	ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");

	viewer.addShaderProgram( flatShader );
	
	//Frame
	FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
	viewer.addRenderable(frame);
	HierarchicalRenderablePtr root = create_branch(flatShader,1);
	HierarchicalRenderablePtr b0 = create_branch(flatShader,1);
	HierarchicalRenderablePtr b1 = create_branch(flatShader,1);
	HierarchicalRenderablePtr b11 = create_branch(flatShader,1);
	HierarchicalRenderablePtr b10 = create_branch(flatShader,1);
	root->setGlobalTransform(getRotationMatrix(-M_PI/2,1,0,0));
	b1->setGlobalTransform(getTranslationMatrix(0,0,1)*getRotationMatrix(M_PI/6,0,1,0));
	b0->setGlobalTransform(getTranslationMatrix(0,0,1)*getRotationMatrix(-M_PI/6,0,1,0));
	b11->setGlobalTransform(getTranslationMatrix(0,0,1)*getRotationMatrix(M_PI/6,0,1,0));
	b10->setGlobalTransform(getTranslationMatrix(0,0,1)*getRotationMatrix(-M_PI/6,0,1,0));
	HierarchicalRenderable :: addChild ( root , b0 ) ;
	HierarchicalRenderable :: addChild ( root , b1 ) ;
	HierarchicalRenderable :: addChild ( b1 , b10 ) ;
	HierarchicalRenderable :: addChild ( b1 , b11 ) ;

	// Add the root of the hierarchy to the viewer
	viewer.addRenderable ( root ) ;
	return root;
}

int main() 
{
	Viewer viewer(1280,720);
	//HierarchicalRenderablePtr root = initialize_scene(viewer);

	HierarchicalRenderablePtr root = initialize_scene2(viewer,{0.2,0.4,0.3,0.1,0.4,0.5,0.3,0.2});
	int t = 0;
	while( viewer.isRunning() )
	{
		viewer.handleEvent();
		viewer.animate();
		viewer.draw();
		viewer.display();
		animate(root, t, 0.003, 0.2, {0,0.1,-0.2,0.3,-0.4,0.5,-0.6,0.7});
		t++;
	}

	return EXIT_SUCCESS;
}
