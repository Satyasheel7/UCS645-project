
#include "RenderLoop.h"
#include <chrono>
#include <thread>

RenderLoop::RenderLoop(const Window& win, bool showFps, bool vSync) :
    window(win),
    renderTimer(RenderTimer(showFps, vSync)),
    pauseSimulation(true),
    maxSimulationIterations(-1),
    maxFps(0)
{}

RenderLoop::RenderLoop()=default;

void RenderLoop::runLoop(std::shared_ptr<ParticleSimulation> particleSimulation) {

    while (!glfwWindowShouldClose(this->window.getWindow()))
    {
        const double frameStart = glfwGetTime();
        this->renderTimer.updateTime(this->window, this->pauseSimulation);

        if(!this->pauseSimulation){
            particleSimulation->update();
            if (this->maxSimulationIterations > 0 &&
                this->renderTimer.getIteration() >= this->maxSimulationIterations) {
                glfwSetWindowShouldClose(this->window.getWindow(), GLFW_TRUE);
            }
        }

        particleSimulation->draw(renderTimer.getDeltaTime());

        // ======================
        // Swap buffers: Front buffer(render) and back buffer (next render)
        glfwSwapBuffers(this->window.getWindow());
        // ======================

        // ======================
        // Checks if any events are triggered (keys pressed/released, mouse moved etc.) and calls the corresponding functions
        glfwPollEvents();
        // ======================

        if (this->maxFps > 0) {
            const double minPeriod = 1.0 / static_cast<double>(this->maxFps);
            const double elapsed = glfwGetTime() - frameStart;
            if (elapsed < minPeriod) {
                std::this_thread::sleep_for(std::chrono::duration<double>(minPeriod - elapsed));
            }
        }
    }
}

void RenderLoop::setPauseSimulation(bool pause) {
    this->pauseSimulation = pause;
}

void RenderLoop::setMaxSimulationIterations(int maxIterations) {
    this->maxSimulationIterations = maxIterations;
}

void RenderLoop::setMaxFps(int fps) {
    this->maxFps = fps > 0 ? fps : 0;
}


int RenderLoop::getIteration() {
    return this->renderTimer.getIteration();
}


RenderLoop::~RenderLoop(){
    this->renderTimer.printFinalStats();
}


