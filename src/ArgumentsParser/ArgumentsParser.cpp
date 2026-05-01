#include "ArgumentsParser.h"
#include <iostream>

ArgumentsParser::ArgumentsParser(int argc, char *argv[]) {
    this->numParticles = 500;
    this->init = InitializationType::GALAXY;
    this->timeStep = 0.0035f;
    this->squaredSoftening = 40.0f;
    this->runParallel = true;
    this->benchmarkIterations = -1;
    this->maxFps = 0;

    std::cout << "============================================\n\n";
    std::cout << "N-body Simulation - Barnes-Hut CPU (Sequential/Parallel)\n\n";
    std::cout << "Usage: " << argv[0] << " [-m seq|par] [-n numParticles] [-i init] [-t timeStep] [-s squaredSoftening] [-f filePath] [-b iterations] [-fps cap]\n\n";

    std::cout << "Available initializations:\n";
    std::cout << "  -i 1  Particles form a CUBE\n";
    std::cout << "  -i 2  Particles form a DISK (galaxy) [default]\n";
    std::cout << "  -i 3  Particles form an equilateral TRIANGLE (3 particles)\n";
    std::cout << "  -i 4  Particles form a SPHERE (surface only)\n";
    std::cout << "  -i 5  Particles form a BALL\n";
    std::cout << "  -i 6  Particles form a CUBE (surface only)\n\n";

    std::cout << "  -n    Number of particles (default: 500)\n";
    std::cout << "  -t    Time step (default: 0.0035)\n";
    std::cout << "  -s    Squared softening (default: 40.0)\n";
    std::cout << "  -m    Solver mode: seq or par (default: par)\n";
    std::cout << "  -b    Auto-run benchmark iterations then close\n";
    std::cout << "  -fps  Cap frame rate (wall clock); disables vsync; 0 = unlimited\n";
    std::cout << "  -f    Path to particle system file\n\n";
    std::cout << "============================================\n\n";

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if ((arg == "-m" || arg == "--mode") && i + 1 < argc) {
            std::string mode = argv[i + 1];
            if (mode == "par" || mode == "parallel") {
                this->runParallel = true;
            } else if (mode == "seq" || mode == "sequential") {
                this->runParallel = false;
            } else {
                std::cerr << "Error: mode must be 'seq' or 'par'\n";
                exit(EXIT_FAILURE);
            }
            i++;
        } else if ((arg == "-b" || arg == "--benchmark-iterations") && i + 1 < argc) {
            int value = std::stoi(argv[i + 1]);
            if (value <= 0) {
                std::cerr << "Error: benchmark iterations must be positive\n";
                exit(EXIT_FAILURE);
            }
            this->benchmarkIterations = value;
            i++;
        } else if ((arg == "-fps" || arg == "--max-fps") && i + 1 < argc) {
            int value = std::stoi(argv[i + 1]);
            if (value < 0) {
                std::cerr << "Error: max fps must be non-negative\n";
                exit(EXIT_FAILURE);
            }
            this->maxFps = value;
            i++;
        } else if (arg == "-n" && i + 1 < argc) {
            int value = std::stoi(argv[i + 1]);
            if (value > 0) {
                this->numParticles = value;
            } else {
                std::cerr << "Error: number of particles must be positive\n";
                exit(EXIT_FAILURE);
            }
            i++;
        } else if ((arg == "-init" || arg == "-i") && i + 1 < argc) {
            int value = std::stoi(argv[i + 1]);
            if (value >= static_cast<int>(InitializationType::CUBE) &&
                value <= static_cast<int>(InitializationType::CUBE_SURFACE)) {
                this->init = static_cast<InitializationType>(value);
            } else {
                std::cerr << "Error: invalid initialization type\n";
                exit(EXIT_FAILURE);
            }
            i++;
        } else if ((arg == "-time-step" || arg == "-t") && i + 1 < argc) {
            this->timeStep = std::stof(argv[i + 1]);
            i++;
        } else if ((arg == "-softening" || arg == "-s") && i + 1 < argc) {
            this->squaredSoftening = std::stof(argv[i + 1]);
            i++;
        } else if ((arg == "-file" || arg == "-f") && i + 1 < argc) {
            filePath = argv[i + 1];
            this->init = InitializationType::SYSTEM_FILE;
            i++;
            std::cout << "Using file initialization: " << filePath << "\n\n";
            return;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            exit(EXIT_FAILURE);
        }
    }

    std::cout << "------------------------------------\n\n";
    std::cout << "Running with:\n\n";
    std::cout << "  Solver    : " << (runParallel ? "parallel" : "sequential") << "\n";
    std::cout << "  Particles : " << numParticles << "\n";
    std::cout << "  Init      : " << init << "\n";
    std::cout << "  Time step : " << timeStep << "\n";
    std::cout << "  Softening : " << squaredSoftening << "\n\n";
    if (benchmarkIterations > 0) {
        std::cout << "  Benchmark : " << benchmarkIterations << " iterations\n\n";
    }
    if (maxFps > 0) {
        std::cout << "  FPS cap   : " << maxFps << " (vsync off)\n\n";
    }
    std::cout << "------------------------------------\n\n";
}

InitializationType ArgumentsParser::getInitializationType() {
    return this->init;
}

size_t ArgumentsParser::getNumParticles() {
    return this->numParticles;
}

float ArgumentsParser::getTimeStep() {
    return this->timeStep;
}

float ArgumentsParser::getSquaredSoftening() {
    return this->squaredSoftening;
}

std::string ArgumentsParser::getFilePath() {
    return this->filePath;
}

bool ArgumentsParser::useParallelSolver() const {
    return this->runParallel;
}

int ArgumentsParser::getBenchmarkIterations() const {
    return this->benchmarkIterations;
}

int ArgumentsParser::getMaxFps() const {
    return this->maxFps;
}
