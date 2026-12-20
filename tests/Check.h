#pragma once
#include <stdexcept>
namespace dot::tests {
inline void check(bool ok, const char *message) {
    if (!ok)
        throw std::runtime_error(message);
}
template<class F> void rejects(F attempt, const char *message) {
    try {
        attempt();
    } catch (const std::logic_error &) {
        return;
    }
    throw std::runtime_error(message);
}
void campaignFlow();
void stage1Props();
void prologueLayout();
} // namespace dot::tests
