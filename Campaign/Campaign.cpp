#include "Campaign.h"
#include "Title.h"
#include <stdexcept>
#include <unordered_set>

namespace dot {
const Node &StoryGraph::find(const std::string &id) const {
    for (const auto &node : nodes)
        if (node.id == id)
            return node;
    throw std::invalid_argument("Unknown campaign node: " + id);
}

void StoryGraph::validate() const {
    std::unordered_set<std::string> ids;
    std::unordered_set<int> shortcuts;
    for (const auto &node : nodes) {
        constexpr auto allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
        if (node.id.empty() || node.id.find_first_not_of(allowed) != std::string::npos ||
            !ids.insert(node.id).second)
            throw std::invalid_argument("Invalid or duplicate campaign ID: " + node.id);
        if (auto factory = std::get_if<StageFactory>(&node.content); factory && !*factory)
            throw std::invalid_argument("Missing factory: " + node.id);
        int key = node.shortcut;
        if (key && (key < VK_F1 || key > VK_F12 || key == VK_F7 || !shortcuts.insert(key).second))
            throw std::invalid_argument("Invalid or duplicate shortcut: " + node.id);
    }
    // Alternate entries may join the main route, but no path may loop.
    auto visit = [&](std::string id) {
        std::unordered_set<std::string> path;
        for (;;) {
            const auto &node = find(id);
            if (!path.insert(id).second)
                throw std::invalid_argument("Campaign cycle at: " + id);
            if (!ids.erase(id) || node.next.empty())
                break;
            id = node.next;
        }
    };
    visit(start);
    for (const auto &entry : alternateStarts)
        visit(entry);
    if (!ids.empty())
        throw std::invalid_argument("Unreachable campaign node: " + *ids.begin());
}

Campaign::Campaign(StoryGraph plan) : route(std::move(plan)) {
    route.validate();
    load(route.start);
}
void Campaign::load(const std::string &id) {
    const auto &node = route.find(id);
    if (auto place = std::get_if<Place>(&node.content)) {
        stage.reset();
        map.load(*place);
        if (map.final() && node.next.empty())
            map.exitRequested = true;
    } else {
        auto next = std::get<StageFactory>(node.content)();
        if (!next)
            throw std::runtime_error("Stage creation failed: " + id);
        if (auto title = dynamic_cast<Title *>(next.get())) {
            title->muted = map.quiet;
            title->sensitivity = sensitivity;
        }
        stage = std::move(next);
    }
    index = size_t(&node - route.nodes.data());
}
bool Campaign::finished() const {
    return current().next.empty() && complete();
}
void Campaign::loseFocus() {
    if (stage)
        stage->loseFocus();
    else
        map.paused = true;
}
void Campaign::tick(Input &in) {
    in.lookScale = sensitivity / 5.f;
    openGithub = false;
    for (const auto &node : route.nodes) {
        if (node.shortcut && in.pressed[node.shortcut]) {
            load(node.id);
            in = {};
            return;
        }
        auto place = std::get_if<Place>(&node.content);
        if (in.pressed[VK_F7] && place && *place == Place::Ward) {
            load(node.id);
            map.atChair();
            in = {};
            return;
        }
    }
    if (stage) {
        if (in.pressed['M'])
            map.quiet = !map.quiet;
        if (auto title = dynamic_cast<Title *>(stage.get())) {
            title->muted = map.quiet;
            title->sensitivity = sensitivity;
            title->tick(in);
            map.quiet = title->muted;
            sensitivity = title->sensitivity;
            openGithub = title->github;
        } else
            stage->tick(in);
    } else if (!map.exitRequested)
        map.tick(in);
    if (complete() && !current().next.empty()) {
        bool boarded = !stage && map.boarding > 0;
        bool fromStage = bool(stage);
        const auto &previous = current();
        load(previous.next);
        if (stage)
            stage->enterFrom(previous.id);
        else if (previous.id == "stage2" && map.place == Place::Service)
            map.beginDormWake();
        else if (boarded && map.train())
            map.fade = 0;
        if (fromStage || stage)
            in = {};
    }
}
void Campaign::draw(Renderer &r, const wchar_t *file) {
    if (stage)
        stage->draw(r, file);
    else
        map.draw(r, file);
}
} // namespace dot
