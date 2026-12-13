#include "FrameRenderable.hpp"
#include "HierarchicalRenderable.hpp"
#include "Utils.hpp"
#include "dynamics/ConstantForceField.hpp"
#include "dynamics/DampingForceField.hpp"
#include "dynamics/DynamicSystem.hpp"
#include "dynamics/DynamicSystemRenderable.hpp"
#include "dynamics/EulerExplicitSolver.hpp"
#include "dynamics/Particle.hpp"
#include "dynamics/ParticleRenderable.hpp"
#include "glm/gtx/matrix_decompose.hpp"
#include "texturing/TexturedMeshRenderable.hpp"
#include "texturing/TexturedPlaneRenderable.hpp"
#include <GeometricTransformation.hpp>
#include <ShaderProgram.hpp>
#include <Viewer.hpp>
#include <cassert>
#include <memory>
#include <vector>

/// Creates a vector of `steps` GeometricTransformation in order to animate a
/// model rotating around `center` with the given `radius`.
std::vector<GeometricTransformation> circleAnimation(const glm::vec3 center,
                                                     float radius, int steps) {
  assert(steps > 0);
  std::vector<GeometricTransformation> animation =
      std::vector<GeometricTransformation>(steps);

  // TODO: animate orientation
  auto scale = glm::vec3(1);

  for (int i = 0; i < steps; i++) {
    auto angle = 2 * M_PI * i / steps;
    auto pos = center + radius * glm::vec3(glm::cos(angle), 0, glm::sin(angle));
    // TODO: generalize to rotations around axes other than y
    auto angles = glm::vec3(0, -M_PI / 2 - angle, 0);
    auto orientation = glm::quat(angles);
    auto transfo = GeometricTransformation(pos, orientation, scale);
    animation[i] = transfo;
  }

  return animation;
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
  // TODO: set wrap option to REPEAT, with the correct factor on texture
  // coordinates
  // TODO: add normals texture
  std::string sand_color_texture = "../textures/sand/basecolor.png";
  auto ground = std::make_shared<TexturedPlaneRenderable>(textureShader,
                                                          sand_color_texture);
  glm::mat4 transform = getTranslationMatrix(0, -3, 0) *
                        getRotationMatrix(M_PI / 2, 1, 0, 0) *
                        getScaleMatrix(10);
  ground->setGlobalTransform(transform);
  HierarchicalRenderable::addChild(systemRenderable, ground);

  // Add collision plane for the ground
  PlanePtr plane =
      std::make_shared<Plane>(glm::vec3(0, 1, 0), glm::vec3(0, -3, 0));
  system->addPlaneObstacle(plane);

  // Create marble falling on the jellyfish, waking it up
  // like a stone falling in the sea
  auto marble = std::make_shared<Particle>(glm::vec3(0, 4, 0),
                                           glm::vec3(-2, 0, 0), 1, 0.2);
  system->addParticle(marble);
  auto marbleRenderable =
      std::make_shared<ParticleRenderable>(defaultShader, marble);
  HierarchicalRenderable::addChild(systemRenderable, marbleRenderable);

  // Create fish
  // FIXME: our poor fish suffered from .obj import
  std::string fishModelPath = "../models/fish.obj";
  std::string fishTexPath = "../textures/fish.png";
  auto fish = std::make_shared<TexturedMeshRenderable>(
      textureShader, fishModelPath, fishTexPath);
  viewer.addRenderable(fish);
  // The fish moves around the center of the scene
  float duration = 10;
  auto fishKeyframes = circleAnimation(glm::vec3(0), 7.5, 36);
  fish->setGlobalTransform(fishKeyframes[0].toMatrix());
  for (int i = 0; i < fishKeyframes.size(); i++) {
    auto keyframe = fishKeyframes[i];
    fish->addGlobalTransformKeyframe(keyframe,
                                     i * duration / fishKeyframes.size());
  }

  // Add gravity to the scene
  auto gravityForceField = std::make_shared<ConstantForceField>(
      system->getParticles(), DynamicSystem::gravity);
  system->addForceField(gravityForceField);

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
