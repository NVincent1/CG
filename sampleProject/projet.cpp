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
#include "lighting/LightedMeshRenderable.hpp"
#include "lighting/Material.hpp"
#include "lighting/PointLightRenderable.hpp"
#include "texturing/TexturedMeshRenderable.hpp"
#include "texturing/TexturedPlaneRenderable.hpp"
#include <GeometricTransformation.hpp>
#include <ShaderProgram.hpp>
#include <Viewer.hpp>
#include <cassert>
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
  pos += glm::vec3{0, 0.5, 0};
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
}

void initialize_scene(Viewer &viewer) {
  // Initialize shaders
  auto textureShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/simpleTextureVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/simpleTextureFragment.glsl");
  viewer.addShaderProgram(textureShader);

  auto defaultShader = std::make_shared<ShaderProgram>(
      "../../sfmlGraphicsPipeline/shaders/defaultVertex.glsl",
      "../../sfmlGraphicsPipeline/shaders/defaultFragment.glsl");
  viewer.addShaderProgram(defaultShader);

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
  // TODO: add normals texture
  std::string sandColorTexture = "../textures/sand/basecolor.png";
  auto ground = std::make_shared<TexturedPlaneRenderable>(textureShader,
                                                          sandColorTexture);
  glm::mat4 transform = getTranslationMatrix(0, -3, 0) *
                        getRotationMatrix(M_PI / 2, 1, 0, 0) *
                        getScaleMatrix(100);
  // set wrap option to REPEAT
  ground->setWrapOption(1);
  ground->updateTextureOption(20);
  ground->setGlobalTransform(transform);
  HierarchicalRenderable::addChild(systemRenderable, ground);

  // Add collision plane for the ground
  PlanePtr plane =
      std::make_shared<Plane>(glm::vec3(0, 1, 0), glm::vec3(0, -3, 0));
  system->addPlaneObstacle(plane);

  // Create castle
  std::string castleModelPath = "../models/castle.obj";
  glm::vec3 sandAmbiant = {253 / 256, 226 / 256, 153 / 256},
            sandDiffuse = {0.7, 0.7, 0.5}, sandSpecular = {0, 0, 0};
  auto sandMaterial =
      std::make_shared<Material>(sandAmbiant, sandDiffuse, sandSpecular, 0);
  auto castle = std::make_shared<LightedMeshRenderable>(
      defaultShader, castleModelPath, sandMaterial);
  transform = getTranslationMatrix(-15, -3.5, -2) *
              getRotationMatrix(M_PI / 2, 0, 1, 0) * getScaleMatrix(1);
  castle->setGlobalTransform(transform);
  viewer.addRenderable(castle);

  // Create marble falling on the jellyfish, waking it up
  // like a stone falling in the sea
  auto marble = std::make_shared<Particle>(glm::vec3(15, 8, 0),
                                           glm::vec3(-6, 0, 0), 1, 0.2);
  system->addParticle(marble);
  auto marbleRenderable =
      std::make_shared<ParticleRenderable>(defaultShader, marble);
  HierarchicalRenderable::addChild(systemRenderable, marbleRenderable);

  // Create jellyfish
  // TODO: replace with proper model
  auto jellyfish = std::make_shared<CubeMeshRenderable>(defaultShader, false);
  HierarchicalRenderable::addChild(systemRenderable, jellyfish);
  animateJellyfish(jellyfish);

  // Create fish
  std::string fishModelPath = "../models/fish.obj";
  std::string fishTexPath = "../textures/fish.png";
  auto fish = std::make_shared<TexturedMeshRenderable>(
      textureShader, fishModelPath, fishTexPath);
  viewer.addRenderable(fish);
  // Put a light on the fish's lamp
  auto fishLight = std::make_shared<PointLight>(
      glm::vec3(1.5, 3, 0), glm::vec3(0, 0, 0), glm::vec3(1, 0, 0),
      glm::vec3(1, 0, 0), 1, 0.5, 0);
  auto fishLightRenderable =
      std::make_shared<PointLightRenderable>(defaultShader, fishLight);
  viewer.addPointLight(fishLight);
  // HierarchicalRenderable::addChild(fish, fishLight); FIXME: THIS LINE CRASHES
  // THE PROGRAM
  // DEBUG ONLY:
  HierarchicalRenderable::addChild(fish, fishLightRenderable);
  transform = getTranslationMatrix(-21, -2.5, -8) *
              getRotationMatrix(1.5, 0, 1, 0) * getScaleMatrix(1);
  fish->setGlobalTransform(transform);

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
