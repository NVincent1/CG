#include "./../../include/dynamics/ParticleRenderable.hpp"
#include "./../../include/gl_helper.hpp"
#include "./../../include/log.hpp"
#include "./../../include/Utils.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

ParticleRenderable::~ParticleRenderable()
{}

ParticleRenderable::ParticleRenderable(ShaderProgramPtr program, const ParticlePtr & particle, unsigned int strips, unsigned int slices) :
    MeshRenderable(program, true),
    m_particle(particle)
{
    std::vector<glm::uvec3> uvec3_indices;
    getUnitIndexedSphere(m_positions, m_normals, uvec3_indices, strips, slices);
    // Need to unpack the indices
    unpack(uvec3_indices, m_indices);

    // WARN: (not reusable) use a specific color for the marble
    m_colors.resize( m_positions.size() );
    for( size_t i = 0; i < m_positions.size(); ++ i )
        m_colors[i] = glm::vec4{207.0 / 256,  216.0 / 256, 154.0 / 256, 1.0};

    update_all_buffers();
}

void ParticleRenderable::do_draw()
{
    //Update the parent and local transform matrix to position the geometric data according to the particle's data.
    const float& pRadius = m_particle->getRadius();
    const glm::vec3& pPosition = m_particle->getPosition();
    glm::mat4 scale = glm::scale(glm::mat4(1.0), glm::vec3(pRadius));
    glm::mat4 translate = glm::translate(glm::mat4(1.0), glm::vec3(pPosition));
    setLocalTransform(translate*scale);
    MeshRenderable::do_draw();
}
