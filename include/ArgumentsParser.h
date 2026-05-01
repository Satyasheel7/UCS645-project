#include "enums.h"
#include <cstddef>
#include <string>

#ifndef N_BODY_ARGUMENTSPARSER_H
#define N_BODY_ARGUMENTSPARSER_H

class ArgumentsParser {
public:
    ArgumentsParser(int argc, char *argv[]);
    InitializationType getInitializationType();
    size_t getNumParticles();
    float getTimeStep();
    float getSquaredSoftening();
    std::string getFilePath();
    bool useParallelSolver() const;
    int getBenchmarkIterations() const;
    /** 0 = unlimited frame rate; >0 caps wall-clock FPS (disables vsync when set). */
    int getMaxFps() const;

private:
    InitializationType init;
    size_t numParticles;
    float timeStep;
    float squaredSoftening;
    std::string filePath;
    bool runParallel;
    int benchmarkIterations;
    int maxFps;
};

#endif //N_BODY_ARGUMENTSPARSER_H
