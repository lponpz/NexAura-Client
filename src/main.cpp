#include "NexAura/ClientCore.hpp"
#include <iostream>

int main() {
    nex::ClientCore client;
    std::cout << "NexAura Client - early core prototype\n" << client.status() << "\n\n";
    for (const auto& feature : client.features())
        std::cout << (feature.enabled ? "[ON ] " : "[OFF] ") << feature.label << " (" << feature.id << ")\n";
    return 0;
}