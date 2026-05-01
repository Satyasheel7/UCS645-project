

#ifndef N_BODY_RENDERLOOP_H
#define N_BODY_RENDERLOOP_H
#include "Window.h"
#include "ParticleSimulation.h"
#include "RenderTimer.h"
#include <memory>

class RenderLoop {
public:
    RenderLoop();
    RenderLoop(const Window& win, bool showFps, bool vSync);
    void runLoop(std::shared_ptr<ParticleSimulation> particleSimulation);
    void setPauseSimulation(bool pause);
    void setMaxSimulationIterations(int maxIterations);
    /** 0 = no pacing; >0 sleeps so each frame is at least 1/maxFps seconds (use with vsync off). */
    void setMaxFps(int maxFps);
    bool getPauseSimulation() {
        return this->pauseSimulation;
    }
    int getIteration();
    ~RenderLoop();
private:
    Window window;
    RenderTimer renderTimer;
    bool pauseSimulation;
    int maxSimulationIterations;
    int maxFps;
};


#endif //N_BODY_RENDERLOOP_H
