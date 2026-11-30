#include "./../../include/dynamics/SpringForceField.hpp"
#include "glm/detail/func_geometric.hpp"
#include <limits>

SpringForceField::SpringForceField(const ParticlePtr p1, const ParticlePtr p2, float stiffness, float equilibriumLength, float damping) :
    m_p1(p1),
    m_p2(p2),
    m_stiffness(stiffness),
    m_equilibriumLength(equilibriumLength),
    m_damping(damping)
{}

void SpringForceField::do_addForce()
{
    //TODO: Implement a damped spring
    //Functions to use:
    //glm::length( vec3 ): Return the length of a vector
    //glm::normalize( vec3 ): Return the normalization of a vector
    //Particle::getVelocity(), Particle::getForce(), Particle::setForce()
    //Nb:   Compute force ONLY IF the displacement length is above std::numeric_limits<float>::epsilon()
    //      Otherwise the computation is useless

    //Compute displacement vector
    auto d = m_p1->getPosition() - m_p2->getPosition();
    //Compute displacement length
    auto dlen = glm::length(d);
    //Compute spring force corresponding to the displacement 
    //If the displacement is measurable by the computer (otherwise no force)
    if (dlen > std::numeric_limits<float>::epsilon()) {
        auto fk21 = -m_stiffness*(dlen - m_equilibriumLength)*glm::normalize(d);
        auto fkc21 = -m_damping*(glm::dot(m_p1->getVelocity()-m_p2->getVelocity(), glm::normalize(d)))*glm::normalize(d);
        m_p1->incrForce(fk21 + fkc21);
        m_p2->incrForce(-fk21 - fkc21);
    }
}

ParticlePtr SpringForceField::getParticle1() const
{
    return m_p1;
}

ParticlePtr SpringForceField::getParticle2() const
{
    return m_p2;
}
