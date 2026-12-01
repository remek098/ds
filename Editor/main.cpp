#include "engine.h"

#include <iostream>
#include <thread>
#include <vector>

int
main(int argc, char *argv[]) {
    std::cout << "Editor;\n";
    ds::print_funny("Hello from Editor through engine's code.");

    ds::Log::Init();

    std::vector<std::jthread> workers;
    for (int i = 0; i < 4; ++i) {
        workers.emplace_back([i]() { ds::Log::Info("Worker {} reporting from background thread!", i); });
    }
    workers.clear(); // Joins all threads

    ds::Log::Warn("All worker threads finished.");
    ds::Log::Shutdown();
    return 0;

}