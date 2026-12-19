#pragma once
#include <string>
#include <vector>
#include <filesystem>

namespace nex {
struct Feature {
    std::string id;
    std::string label;
    bool enabled{false};
};

class ClientCore {
public:
    ClientCore();
    bool setEnabled(const std::string& id, bool enabled);
    const std::vector<Feature>& features() const noexcept;
    std::string status() const;
private:
    std::vector<Feature> features_;
};
}