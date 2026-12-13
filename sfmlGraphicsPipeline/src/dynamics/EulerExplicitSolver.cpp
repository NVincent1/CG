#include "./../../include/dynamics/EulerExplicitSolver.hpp"
#include <ostream>

EulerExplicitSolver::EulerExplicitSolver()
{

}

EulerExplicitSolver::~EulerExplicitSolver()
{

}

void EulerExplicitSolver::do_solve(const float& dt, std::vector<ParticlePtr>& particles)
{
    for(ParticlePtr p : particles)
    {
        if(!p->isFixed())
        {
            p->setVelocity(p->getVelocity() + 1/p->getMass()*dt*p->getForce());
        }
        p->setPosition(p->getPosition()+dt*p->getVelocity());
    }
}
