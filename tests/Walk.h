#pragma once
#include "../Campaign/Campaign.h"
#include <initializer_list>
#include <string_view>
#include <stdexcept>

namespace dot::tests {
// Scripted walks only know how to solve their own rooms. Follow real edges in order,
// skipping other teams' nodes. Stop at the last selected node to test its end screen.
inline StoryGraph walk(std::initializer_list<std::string_view> ids) {
    const auto route = story();
    route.validate();
    StoryGraph path;
    for (std::string id = ids.size() ? std::string(*ids.begin()) : route.start; !id.empty();) {
        const auto &node = route.find(id);
        if (std::find(ids.begin(), ids.end(), id) != ids.end()) {
            if (path.nodes.empty())
                path.start = id;
            else
                path.nodes.back().next = id;
            path.nodes.push_back(node);
            path.nodes.back().next.clear();
        }
        id = node.next;
    }
    if (path.nodes.size() != ids.size())
        throw std::logic_error("Scripted walk references an unknown node");
    return path;
}
} // namespace dot::tests
