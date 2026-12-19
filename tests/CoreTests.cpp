#include "NexAura/ClientCore.hpp"
#include <cassert>

int main() {
    nex::ClientCore core;
    assert(!core.features().empty());
    assert(core.setEnabled("visual_theme", true));
    assert(!core.setEnabled("not_a_feature", true));
    return 0;
}