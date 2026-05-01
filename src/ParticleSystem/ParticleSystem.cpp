#include "ParticleSystem.h"
#include <algorithm>

ParticleSystem::ParticleSystem(const std::vector<Particle> &particles) {
    this->numParticles = particles.size();
    this->velocities    = new glm::vec4[this->numParticles]();
    this->accelerations = new glm::vec4[this->numParticles]();
    this->positions     = new glm::vec4[this->numParticles]();
    this->masses        = new glm::vec4[this->numParticles]();
    this->forces        = new glm::vec4[this->numParticles]();

    for (unsigned int i = 0; i < this->numParticles; i++) {
        this->velocities[i]    = particles[i].velocity;
        this->accelerations[i] = particles[i].acceleration;
        this->positions[i]     = particles[i].position;
        this->masses[i]        = glm::vec4(particles[i].mass, 0, 0, 0);
        this->forces[i]        = glm::vec4(0.f);
    }

    this->configureCpuBuffers();
}

ParticleSystem::ParticleSystem(ParticleSystem* other) {
    this->numParticles  = other->size();
    this->velocities    = new glm::vec4[this->numParticles]();
    this->accelerations = new glm::vec4[this->numParticles]();
    this->positions     = new glm::vec4[this->numParticles]();
    this->masses        = new glm::vec4[this->numParticles]();
    this->forces        = new glm::vec4[this->numParticles]();

    for (unsigned int i = 0; i < this->numParticles; i++) {
        this->velocities[i]    = other->getVelocities()[i];
        this->accelerations[i] = other->getAccelerations()[i];
        this->positions[i]     = other->positions[i];
        this->masses[i]        = other->masses[i];
        this->forces[i]        = other->forces[i];
    }
}

void ParticleSystem::configureCpuBuffers() {
    GLbitfield flags = GL_MAP_READ_BIT | GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;

    positions_SSBO.createBufferStorage(sizeof(glm::vec4) * this->size(), this->getPositions(), 0, flags);
    glm::vec4* positions = (glm::vec4*)positions_SSBO.mapBufferRange(0, sizeof(glm::vec4) * this->size(), flags);
    this->setPositions(positions);

    velocities_SSBO.createBufferStorage(sizeof(glm::vec4) * this->size(), this->getVelocities(), 1, flags);
    glm::vec4* velocities = (glm::vec4*)velocities_SSBO.mapBufferRange(0, sizeof(glm::vec4) * this->size(), flags);
    this->setVelocities(velocities);

    accelerations_SSBO.createBufferStorage(sizeof(glm::vec4) * this->size(), this->getAccelerations(), 2, flags);
    glm::vec4* accelerations = (glm::vec4*)accelerations_SSBO.mapBufferRange(0, sizeof(glm::vec4) * this->size(), flags);
    this->setAccelerations(accelerations);
}

void ParticleSystem::setAccelerations(glm::vec4 *newAccelerations) {
    delete[] this->accelerations;
    this->accelerations = newAccelerations;
}

void ParticleSystem::setMasses(glm::vec4 *newMasses) {
    delete[] this->masses;
    this->masses = newMasses;
}

void ParticleSystem::setForces(glm::vec4 *newForces) {
    delete[] this->forces;
    this->forces = newForces;
}

void ParticleSystem::setPositions(glm::vec4 *newPositions) {
    delete[] this->positions;
    this->positions = newPositions;
}

void ParticleSystem::setVelocities(glm::vec4 *newVelocities) {
    delete[] this->velocities;
    this->velocities = newVelocities;
}

std::ostream& operator<<(std::ostream& os, const ParticleSystem& system) {
    os << "Particle System with " << system.numParticles << " particles:\n";
    for (unsigned int i = 0; i < system.numParticles; ++i) {
        os << "Particle ID: " << i << "\n";
        os << "Position: (" << system.positions[i].x << ", " << system.positions[i].y << ", " << system.positions[i].z << ")\n";
        os << "Velocity: (" << system.velocities[i].x << ", " << system.velocities[i].y << ", " << system.velocities[i].z << ")\n";
        os << "Acceleration: (" << system.accelerations[i].x << ", " << system.accelerations[i].y << ", " << system.accelerations[i].z << ")\n";
        os << "Mass: " << system.masses[i].x << "\n";
    }
    return os;
}
