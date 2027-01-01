#include "LevelGenerator.hpp"

#include <algorithm>
#include <cctype>
#include <string_view>

namespace helperbot {
    namespace {
        std::string lowercase(std::string const& text) {
            auto result = text;
            std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
            });
            return result;
        }

        bool contains(std::string const& text, std::string_view word) {
            return text.find(word) != std::string::npos;
        }
    }

    GeneratedLevel generateLevel(std::string const& prompt) {
        auto text = lowercase(prompt);
        GeneratedLevel level;

        if (contains(text, "underwater") || contains(text, "ocean") || contains(text, "sea")) {
            level.name = "Tidal Trial";
        }
        else if (contains(text, "space") || contains(text, "galaxy") || contains(text, "planet")) {
            level.name = "Starbound Run";
        }
        else if (contains(text, "forest") || contains(text, "nature") || contains(text, "jungle")) {
            level.name = "Wild Growth";
        }
        else if (contains(text, "neon") || contains(text, "cyber") || contains(text, "city")) {
            level.name = "Neon Sprint";
        }
        else {
            level.name = "Helper Bot Level";
        }

        auto const isEasy = contains(text, "easy") || contains(text, "beginner") || contains(text, "relax");
        auto const isHard = contains(text, "hard") || contains(text, "demon") || contains(text, "challenging");
        auto const gap = isEasy ? 360 : isHard ? 240 : 300;
        auto const obstacleCount = isEasy ? 8 : 12;

        level.levelString = ";";
        level.objectCount = 0;
        auto appendSpike = [&level](int x) {
            level.levelString += "1,8,2," + std::to_string(x) + ",3,15;";
            ++level.objectCount;
        };

        for (int i = 0; i < obstacleCount; ++i) {
            auto const x = 330 + i * gap;
            appendSpike(x);
            if (isHard && i % 4 == 3) {
                appendSpike(x + 30);
            }
        }

        return level;
    }
}
