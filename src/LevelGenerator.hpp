#pragma once

#include <string>

namespace helperbot {
    struct GeneratedLevel {
        std::string name;
        std::string levelString;
        int objectCount;
    };

    GeneratedLevel generateLevel(std::string const& prompt);
}
