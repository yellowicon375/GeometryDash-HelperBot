#include "DesignPlan.hpp"

#include <cassert>

int main() {
    auto plan = helperbot::createOfflinePlan("An easy underwater ship level");
    assert(plan.theme == "Underwater ruins");
    assert(plan.difficulty == "Easy");
    assert(plan.gameplay.find("ship passage") != std::string::npos);
    assert(!plan.decoration.empty());
    assert(!plan.effects.empty());
    assert(!plan.pacing.empty());

    auto harderPlan = helperbot::createOfflinePlan("A challenging space demon level");
    assert(harderPlan.theme == "Deep space");
    assert(harderPlan.difficulty == "Demon (design target)");
    assert(helperbot::formatPlan(harderPlan).find("DIFFICULTY TARGET") != std::string::npos);
}
