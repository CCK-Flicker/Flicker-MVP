#pragma once
#include "Stage.h"
#include "../Prologue/Map.h"
#include <memory>
#include <variant>

namespace dot {
using StageFactory = std::unique_ptr<Stage> (*)();
template <class T> std::unique_ptr<Stage> makeStage() {
    return std::make_unique<T>();
}

struct Node {
    std::string id;
    std::variant<Place, StageFactory> content;
    std::string next;
    int shortcut = 0;
};
struct StoryGraph {
    std::string start;
    std::vector<Node> nodes;
    std::vector<std::string> alternateStarts{};
    const Node &find(const std::string &id) const;
    void validate() const;
};
StoryGraph story();
StoryGraph playableStory();

struct Campaign {
    Map map;
    int sensitivity = 5;
    bool openGithub = false;
    std::unique_ptr<Stage> stage;
    explicit Campaign(StoryGraph route = story());
    const Node &current() const { return route.nodes[index]; }
    void load(const std::string &id);
    bool finished() const;
    bool paused() const { return stage ? stage->paused : map.paused; }
    bool capture() const {
        return !finished() && (stage ? stage->capture() : !map.paused && !map.final());
    }
    void loseFocus();
    void tick(Input &in);
    void draw(Renderer &r, const wchar_t *file = nullptr);

  private:
    StoryGraph route;
    size_t index = 0;
    bool complete() const { return stage ? stage->finished() : map.exitRequested; }
};
} // namespace dot
