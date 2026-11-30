#include <iostream>
#include "engine.h"

int
main(int argc, char *argv[]) {
    std::cout << "Sandbox;\n";
    ds::print_funny("Hello from Sanbox through engine's code.");
    ds::Log::Init();
    ds::Log::Info("Engine initialized! Version: {}.{}", 0, 1);
    ds::Log::Warn("Low memory warning: {} MB left", 128);
    ds::Log::Error("Failed to load shader: {}", "default.hlsl");
    ds::Log::Shutdown();
    return 0;
}