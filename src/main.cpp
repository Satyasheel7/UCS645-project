#include <memory>
#include "ArgumentsParser.h"

#include "ParticleSystemCubeInitializer.h"
#include "ParticleSystemGalaxyInitializer.h"
#include "ParticleSystemLagrange.h"
#include "ParticleSystemSphere.h"
#include "ParticleSystemBall.h"
#include "ParticleSystemCubeSurface.h"
#include "ParticleSystemFile.h"

#include "ParticleSolverBHutCPUSeq.h"
#include "ParticleSolverBHutCPUParallel.h"

#include "WindowInputManager.h"

int main(int argc, char *argv[])
{
    ArgumentsParser args(argc, argv);

    glm::vec3 worldDimensions(5.f);
    glm::vec2 windowDim(1300, 750);
    Window window(windowDim, "N-body simulation - Barnes-Hut");

    const int maxFps = args.getMaxFps();
    const bool vSync = maxFps <= 0;
    RenderLoop renderLoop(window, true, vSync);
    renderLoop.setMaxFps(maxFps);

    std::unique_ptr<ParticleSystemInitializer> particleSystemInitializer;

    std::string filePath = args.getFilePath();

    switch (args.getInitializationType()) {
        case InitializationType::GALAXY:
            particleSystemInitializer = std::make_unique<ParticleSystemGalaxyInitializer>(args.getNumParticles());
            break;
        case InitializationType::CUBE:
            particleSystemInitializer = std::make_unique<ParticleSystemCubeInitializer>(args.getNumParticles());
            break;
        case InitializationType::LAGRANGE:
            particleSystemInitializer = std::make_unique<ParticleSystemLagrange>();
            break;
        case InitializationType::SPHERE:
            particleSystemInitializer = std::make_unique<ParticleSystemSphere>(args.getNumParticles());
            break;
        case InitializationType::BALL:
            particleSystemInitializer = std::make_unique<ParticleSystemBall>(args.getNumParticles());
            break;
        case InitializationType::CUBE_SURFACE:
            particleSystemInitializer = std::make_unique<ParticleSystemCubeSurface>(args.getNumParticles());
            break;
        case InitializationType::SYSTEM_FILE:
            particleSystemInitializer = std::make_unique<ParticleSystemFile>(filePath);
            break;
        default:
            exit(EXIT_FAILURE);
    }

    std::unique_ptr<ParticleSolver> solver;
    if (args.useParallelSolver()) {
        solver = std::make_unique<ParticleSolverBHutCPUParallel>(
            args.getTimeStep(), args.getSquaredSoftening(), args.getNumParticles()
        );
    } else {
        solver = std::make_unique<ParticleSolverBHutCPUSeq>(
            args.getTimeStep(), args.getSquaredSoftening(), args.getNumParticles()
        );
    }

    auto particleSimulation = std::make_shared<ParticleSimulation>(
        std::move(particleSystemInitializer),
        std::move(solver),
        worldDimensions,
        windowDim
    );

    WindowInputManager windowInputManager(&window, &renderLoop, particleSimulation);
    if (args.getBenchmarkIterations() > 0) {
        renderLoop.setPauseSimulation(false);
        renderLoop.setMaxSimulationIterations(args.getBenchmarkIterations());
    }
    renderLoop.runLoop(particleSimulation);
}
