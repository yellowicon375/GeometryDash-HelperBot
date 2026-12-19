#pragma once

#include <string>

namespace helperbot {
    struct DesignPlan {
        std::string theme;
        std::string difficulty;
        std::string gameplay;
        std::string decoration;
        std::string effects;
        std::string pacing;
    };

    DesignPlan createOfflinePlan(std::string const& prompt);
    std::string formatPlan(DesignPlan const& plan);
}
