#include "Check.h"
#include <iostream>
#include <string_view>
int main(int argc, char **argv) {
    using namespace dot::tests;
    try {
        std::string_view id = argc == 2 ? argv[1] : "";
        if (id == "campaign_flow")
            campaignFlow();
        else if (id == "stage1_props")
            stage1Props();
        else if (id == "prologue_layout")
            prologueLayout();
        else
            throw std::invalid_argument("Unknown test");
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
