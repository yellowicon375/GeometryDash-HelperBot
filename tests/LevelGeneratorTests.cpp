#include "LevelGenerator.hpp"

#include <cassert>

int main() {
    auto normal = helperbot::generateLevel("A neon city level");
    assert(normal.name == "Neon Sprint");
    assert(normal.objectCount == 12);
    assert(normal.levelString.starts_with(';'));
    assert(normal.levelString.find("1,8,2,330,3,15;") != std::string::npos);

    auto easy = helperbot::generateLevel("An easy underwater level");
    assert(easy.name == "Tidal Trial");
    assert(easy.objectCount == 8);

    auto hard = helperbot::generateLevel("A challenging space level");
    assert(hard.name == "Starbound Run");
    assert(hard.objectCount == 15);
    assert(hard.levelString.find("1,8,2,1050,3,15;1,8,2,1080,3,15;") != std::string::npos);
}
