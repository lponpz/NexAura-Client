#include "NexAura/ModuleSystem.hpp"
#include <cassert>
#include <algorithm>
int main(){
    nex::ModuleSystem s;
    assert(s.all().size()==91);
    assert(s.find("fps_display")!=nullptr);
    assert(s.find("java_server_bridge")!=nullptr);
    assert(s.find("geyser_compatibility_check")!=nullptr);
    assert(s.find("credential_protection")!=nullptr);
    assert(s.find("unknown")==nullptr);
    const auto before=s.enabledCount();
    assert(s.toggle("fps_display"));
    assert(s.enabledCount()==before-1);
    assert(s.setEnabled("fps_display",true));
    assert(!s.setEnabled("no_such_module",true));
    assert(!s.toggle("no_such_module"));
    assert(s.search("this phrase should not match any module").empty());
    assert(!s.search("hud").empty());
    assert(!s.search("Geyser").empty());
    const auto categories=s.categories();
    assert(std::find(categories.begin(),categories.end(),"Performance")!=categories.end());
    assert(std::find(categories.begin(),categories.end(),"Profiles")!=categories.end());
    s.setEnabled("coordinates",true); s.resetDefaults();
    assert(!s.find("coordinates")->enabled);
    assert(s.find("fps_display")->enabled);
    return 0;
}
