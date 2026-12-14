#include "CubeMeshRenderable.hpp"
#include "FrameRenderable.hpp"
#include "HierarchicalRenderable.hpp"
#include "KeyframedHierarchicalRenderable.hpp"
#include "Renderable.hpp"
#include "Utils.hpp"
#include "dynamics/ConstantForceField.hpp"
#include "dynamics/DampingForceField.hpp"
#include "dynamics/DynamicSystem.hpp"
#include "dynamics/DynamicSystemRenderable.hpp"
#include "dynamics/EulerExplicitSolver.hpp"
#include "dynamics/Particle.hpp"
#include "dynamics/ParticleRenderable.hpp"
#include "glm/detail/type_vec.hpp"
#include "lighting/DirectionalLightRenderable.hpp"
#include "lighting/LightedMeshRenderable.hpp"
#include "lighting/Material.hpp"
#include "lighting/PointLightRenderable.hpp"
#include "texturing/MultiTexturedQuadRenderable.hpp"
#include "texturing/TexturedMeshRenderable.hpp"
#include <GeometricTransformation.hpp>
#include <ShaderProgram.hpp>
#include <Viewer.hpp>
#include <cassert>
#include <dynamics/SpringForceFieldRenderable.hpp>
#include <dynamics/SpringListRenderable.hpp>
#include <memory>
#include <vector>

void animateJellyfish(KeyframedHierarchicalRenderablePtr jellyfish) {
  GeometricTransformation transfo;
  glm::vec3 pos, scale = {1, 1, 1};
  glm::quat orient = glm::quat({0, 0, 0});
  float time = 0;
  pos = {6.5, -2.8, 0};

  // stall for 4 sec
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, 0);
  time += 4;
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // wake up
  pos += glm::vec3{0, 2, 0};
  time += 2;
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // move towards the castle
  pos += glm::vec3{-16, 0, 0};
  time += 10;
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // look left
  time += 1;
  transfo = {pos, glm::quat({0, 1, 0}), scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // then right, see light
  time += 2;
  transfo = {pos, glm::quat({0, -1, 0}), scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  time += 0.3;
  orient = glm::quat({0, -1.8, 0});
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // move towards the light
  time += 7;
  pos += glm::vec3{-2.5, 0, -11};
  orient = glm::quat({0, -2, 0});
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // rotate a bit
  time += 1;
  orient = glm::quat({0, 0, 0});
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  time += 3;
  pos += glm::vec3{-6, 0, -0.5};
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // bounce (surprise)
  time += 0.2;
  pos += glm::vec3{0, 0.2, 0};
  orient = glm::quat({0, M_PI / 2, 0});
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);
  time += 0.2;
  pos -= glm::vec3{0, 0.2, 0};
  orient = glm::quat({0, M_PI, 0});
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  // move to exit (faster than arrival)
  time += 1.5;
  pos -= glm::vec3{-6, 0, -0.5};
  orient = glm::quat({0, 2, 0});
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  time += 3;
  pos -= glm::vec3{-2.5, 0, -11};
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);

  time += 3;
  pos += glm::vec3{15, 0, 0};
  transfo = {pos, orient, scale};
  jellyfish->addGlobalTransformKeyframe(transfo, time);
}

void animateMarbleLight(KeyframedHierarchicalRenderablePtr marbleLight) {
  glm::quat orient = {1, 0, 0, 0};
  glm::vec3 scale = {1, 1, 1};
  // marble light follows the light at first
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{15, 8, 0}, orient, scale}, 0);
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{6.5, -2.8, 0}, orient, scale}, 2.06);
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{-30, -2.8, 0}, orient, scale}, 14.6);

  // visible in the corner
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{-15, 0, -10}, orient, scale}, 15);
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{-15, 0, -10}, orient, scale}, 19);
  marbleLight->addGlobalTransformKeyframe(
      GeometricTransformation{{-25, 0, -10}, orient, scale}, 25);
}

void animateFish(KeyframedHierarchicalRenderablePtr fish,
                 KeyframedHierarchicalRenderablePtr fishLight) {
  // TODO: somehow we cannot add the light as a child to the fish, so we
  // manually animate it here (but it lacks proper orientation animation).
  glm::vec3 lightOffset = glm::vec3(0, 2.5, 0);

  // jellyfish gets scared at sec. 30, so stay idle until this point
  float time = 30;
  glm::quat orient = glm::quat({0, 1.5, 0});
  glm::vec3 scale = {1, 1, 1}, pos = {-21, -2.5, -8};

  fish->addGlobalTransformKeyframe({pos, orient, scale}, 0);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale}, 0);
  fish->addGlobalTransformKeyframe({pos, orient, scale}, time);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale},
                                        time);

  // follow the jellyfish (just a bit faster)
  time += 1.5;
  pos = glm::vec3{-19, -2.5, -12};
  orient = glm::quat({0, -M_PI / 4, 0});
  fish->addGlobalTransformKeyframe({pos, orient, scale}, time);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale},
                                        time);

  // copied from animateJellyfish
  time += 1.4;
  pos -= glm::vec3{-6, 0, -0.5};
  orient = glm::quat({0, 0, 0});
  fish->addGlobalTransformKeyframe({pos, orient, scale}, time);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale},
                                        time);

  time += 2.9;
  pos -= glm::vec3{-2.5, 0, -11};
  orient = glm::quat({0, -M_PI / 4, 0});
  fish->addGlobalTransformKeyframe({pos, orient, scale}, time);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale},
                                        time);

  time += 2.9;
  pos += glm::vec3{15, 0, 0};
  orient = glm::quat({0, 0, 0});
  fish->addGlobalTransformKeyframe({pos, orient, scale}, time);
  fishLight->addGlobalTransformKeyframe({pos + lightOffset, orient, scale},
                                        time);
}

std::tuple<ParticlePtr, SpringListRenderablePtr> tentacle(Viewer& viewer, DynamicSystemPtr& system, DynamicSystemRenderablePtr &systemRenderable, float x, float z)
{
    //Initialize a shader for the following renderables
    ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");
    ShaderProgramPtr instancedShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/instancedVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/instancedFragment.glsl");
    viewer.addShaderProgram( flatShader );
    viewer.addShaderProgram( instancedShader );

    //Initialize particle attributes (radius, mass)
    float pr = 0.1, pm = 10.0;
    glm::vec3 px(0.0,0.0,0.0), pv(0.0,0.0,0.0);

    //Create particles on a squared uniform grid starting at origin
    std::vector<ParticlePtr> particles;
    glm::vec3 origin(0.25+x,0,0.25+z), displacement(0.0,0.0,0.0);
    int particlePerLine = 5;
    float gridWidth=1.0, gridHeight=1.0;
    float xstep = gridWidth / (float)(particlePerLine-1);
    float zstep = gridHeight / (float)(particlePerLine-1);

    float l0 = 0.5*gridWidth / (particlePerLine-1);

    particles.resize(particlePerLine);
    for( size_t i = 0; i < particlePerLine; ++ i )
    {
            displacement = glm::vec3(i*xstep,0.0, 0.0);
            px = origin + displacement;
            particles[i] = std::make_shared<Particle>( px, pv, pm, pr );
            system->addParticle( particles[i] );
    }

    //Fix particles on the y-borders
    for( size_t j = 0; j < particlePerLine; ++ j )
    {
        particles[0]->setFixed( true );
        // particles[10*particlePerLine+j]->setFixed( true );
    }

    //Initialize springs attributes (stiffness, rest length, damping)
    float stiffness = 1e3, damping = 5.0;

    //Create springs between particles of the grid, horizontally and vertically
    //Store them in a list
    std::list<SpringForceFieldPtr> springForceFields;
    //Border case 2
    for( size_t i = 1; i < particlePerLine; ++ i )
    {
        SpringForceFieldPtr spring = std::make_shared<SpringForceField>( particles[(i-1)], particles[i], stiffness, l0, damping );
        springForceFields.push_back(spring);
        system->addForceField( spring );
    }


    //Create a particleListRenderable to efficiently visualize the particles of the system
    //ParticleListRenderablePtr particleListRenderable = std::make_shared<ParticleListRenderable>( instancedShader, particles);

    //Create a springListRenderable to efficiently visualize the springs of the system
    glm::vec4 color = {0.2, 0.5, 1.0, 1.0};
    SpringListRenderablePtr springsRenderable = std::make_shared<SpringListRenderable>(flatShader, springForceFields, color);
    //HierarchicalRenderable::addChild( particleListRenderable, springsRenderable );

    return {particles[0],springsRenderable};
}

std::vector<std::tuple<ParticlePtr, SpringListRenderablePtr>> tentacles(Viewer& viewer, DynamicSystemPtr& system, DynamicSystemRenderablePtr &systemRenderable, float sz, int n_tentacle, float x, float z) {
	std::vector<std::tuple<ParticlePtr, SpringListRenderablePtr>> tentacles(n_tentacle);
	float a = 0;
	for (auto& t : tentacles) {
		t = tentacle(viewer, system, systemRenderable, x+sz*sin(a), z+sz*cos(a));
		a += 2*M_PI/n_tentacle;
	}
	return tentacles;
}

std::vector<ParticlePtr> initialize_scene(Viewer &viewer) {
  // Initialize shaders
  auto textureShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/simpleTextureVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/simpleTextureFragment.glsl");
  viewer.addShaderProgram(textureShader);

  auto defaultShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/defaultVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/defaultFragment.glsl");
  viewer.addShaderProgram(defaultShader);

  auto phongShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/phongVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/phongFragment.glsl");
  viewer.addShaderProgram(phongShader);

  auto multiTexNormalShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/multiTextureVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/multiTextureNormalFragment.glsl");
  viewer.addShaderProgram(multiTexNormalShader);

  auto frame = std::make_shared<FrameRenderable>(defaultShader);
  viewer.addRenderable(frame);

  // Create dynamic system and renderable
  auto system = std::make_shared<DynamicSystem>();
  auto solver = std::make_shared<EulerExplicitSolver>();
  system->setSolver(solver);
  system->setDt(0.01);
  system->setCollisionsDetection(true);
  system->setRestitution(0.4f);
  auto systemRenderable = std::make_shared<DynamicSystemRenderable>(system);
  viewer.addRenderable(systemRenderable);

  // Create ground plane
  std::string sandColorTexture = "../textures/sand/basecolor.png";
  std::string sandNormalTexture = "../textures/sand/normal.png";
  auto ground = std::make_shared<MultiTexturedQuadRenderable>(
      multiTexNormalShader, sandColorTexture, sandNormalTexture);
  glm::mat4 transform = getTranslationMatrix(0, -3, 0) *
                        getRotationMatrix(M_PI / 2, 1, 0, 0) *
                        getScaleMatrix(100);
  ground->setGlobalTransform(transform);
  HierarchicalRenderable::addChild(systemRenderable, ground);

  // Add collision plane for the ground
  PlanePtr plane =
      std::make_shared<Plane>(glm::vec3(0, 1, 0), glm::vec3(0, -3, 0));
  system->addPlaneObstacle(plane);

  // Create castle
  std::string castleModelPath = "../models/castle.obj";
  glm::vec3 sandAmbiant = {140.0 / 256, 115.0 / 256, 80.0 / 256},
            sandDiffuse = {0.7, 0.7, 0.5}, sandSpecular = {0, 0, 0};
  auto sandMaterial =
      std::make_shared<Material>(sandAmbiant, sandDiffuse, sandSpecular, 0);
  auto castle = std::make_shared<LightedMeshRenderable>(
      phongShader, castleModelPath, sandMaterial);
  transform = getTranslationMatrix(-15, -3.5, -2) *
              getRotationMatrix(M_PI / 2, 0, 1, 0) * getScaleMatrix(1);
  castle->setGlobalTransform(transform);
  viewer.addRenderable(castle);

  // Create marble falling on the jellyfish, waking it up
  // like a stone falling in the sea
  auto marble = std::make_shared<Particle>(glm::vec3(15, 8, 0),
                                           glm::vec3(-6, 0, 0), 1, 0.2);
  // TODO: switch to a textured particle renderable?
  system->addParticle(marble);
  auto marbleRenderable =
      std::make_shared<ParticleRenderable>(defaultShader, marble);
  HierarchicalRenderable::addChild(systemRenderable, marbleRenderable);

  // Add a on the same path as the particle
  glm::vec3 marbleColor = {207.0 / 256, 216.0 / 256, 154.0 / 256};
  auto marbleLight =
      std::make_shared<PointLight>(glm::vec3(0, -2, 0), glm::vec3(0, 0, 0),
                                   marbleColor, marbleColor, 0, 0.2, 0.3);
  viewer.addPointLight(marbleLight);
  animateMarbleLight(marbleLight);

  // Create jellyfish
  // TODO: replace with proper model
  auto tuple =
      tentacles(viewer, system, systemRenderable, 0.55, 8, -0.25, -0.25);
  auto jellyfish = std::make_shared<CubeMeshRenderable>(defaultShader, false);
  HierarchicalRenderable::addChild(systemRenderable, jellyfish);
  for (auto t : tuple) {
    HierarchicalRenderable::addChild(jellyfish, std::get<1>(t));
  }
  animateJellyfish(jellyfish);

  // Create fish
  std::string fishModelPath = "../models/fish.obj";
  std::string fishTexPath = "../textures/fish.png";
  auto fish = std::make_shared<TexturedMeshRenderable>(
      textureShader, fishModelPath, fishTexPath);
  viewer.addRenderable(fish);
  // Put a light on the fish's lamp
  auto fishLight =
      std::make_shared<PointLight>(glm::vec3(1.5, 3, 0), glm::vec3(0, 0, 0),
                                   marbleColor, marbleColor, 0, 0.2, 0.3);
  viewer.addPointLight(fishLight);
  animateFish(fish, fishLight);

  // Define a directional light for the whole scene
  glm::vec3 d_direction = glm::normalize(glm::vec3(-1.0, -1.0, -1.0));
  glm::vec3 d_ambient(0.5, 0.5, 0.5), d_diffuse(0.3, 0.3, 0.1),
      d_specular(0.3, 0.3, 0.1);
  glm::vec3 lightPosition(0.0, 5.0, 8.0);
  DirectionalLightPtr directionalLight = std::make_shared<DirectionalLight>(
      d_direction, d_ambient, d_diffuse, d_specular);
  directionalLight->setGlobalTransform(getTranslationMatrix(lightPosition) *
                                       directionalLight->getGlobalTransform());
  DirectionalLightRenderablePtr directionalLightRenderable =
      std::make_shared<DirectionalLightRenderable>(defaultShader,
                                                   directionalLight);
  auto localTransformation = getScaleMatrix(0.5);
  directionalLightRenderable->setLocalTransform(localTransformation);
  viewer.addDirectionalLight(directionalLight);
  viewer.addRenderable(directionalLightRenderable);

  viewer.setBackgroundColor(
      glm::vec4{24.0 / 256, 68.0 / 256, 127.0 / 256, 1.0});

  // Add gravity to the scene
  auto gravityForceField = std::make_shared<ConstantForceField>(
      system->getParticles(), DynamicSystem::gravity);
  system->addForceField(gravityForceField);

  // Add a small force field to the marble so that it keeps rolling
  std::vector<ParticlePtr> marbleVec = {marble};
  auto marblePushForce =
      std::make_shared<ConstantForceField>(marbleVec, glm::vec3(-3, 0, 0));
  system->addForceField(marblePushForce);

  // Initialize a force field that apply to all the particles of the system to
  // simulate vicosity (air friction)
  float dampingCoefficient = 1.0;
  auto dampingForceField = std::make_shared<DampingForceField>(
      system->getParticles(), dampingCoefficient);
  system->addForceField(dampingForceField);

  std::vector<ParticlePtr> ret;
  for (auto x : tuple) {
    ret.push_back(std::get<0>(x));
  }
  return ret;
}

int main() {
  Viewer viewer(1280, 720, glm::vec4(0.8, 0.8, 0.8, 1.0));
  initialize_scene(viewer);

  viewer.startAnimation();

  while (viewer.isRunning()) {
    viewer.handleEvent();
    viewer.animate();
    viewer.draw();
    viewer.display();
  }

  return EXIT_SUCCESS;
}
