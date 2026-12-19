#include "DesignPlan.hpp"

#include <algorithm>
#include <cctype>
#include <string_view>

namespace helperbot {
    namespace {
        bool contains(std::string const& text, std::string_view word) {
            return text.find(word) != std::string::npos;
        }

        std::string lowercase(std::string const& text) {
            auto result = text;
            std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
            });
            return result;
        }
    }

    DesignPlan createOfflinePlan(std::string const& prompt) {
        auto text = lowercase(prompt);
        DesignPlan plan;

        if (contains(text, "underwater") || contains(text, "ocean") || contains(text, "sea")) {
            plan.theme = "Underwater ruins";
            plan.decoration = "Frame the route with coral, kelp, bubbles, and layered stone ruins. Keep foreground silhouettes clear of the player's path.";
            plan.effects = "Use a cool blue palette, slow bubble particles, gentle pulses on beat, and restrained water-like color shifts.";
        }
        else if (contains(text, "space") || contains(text, "galaxy") || contains(text, "planet")) {
            plan.theme = "Deep space";
            plan.decoration = "Use a sparse starfield, distant planet silhouettes, and clean geometric foreground structures.";
            plan.effects = "Use slow parallax, subtle glow, and beat-synced color pulses; reserve flashes for section transitions.";
        }
        else if (contains(text, "forest") || contains(text, "nature") || contains(text, "jungle")) {
            plan.theme = "Overgrown wilderness";
            plan.decoration = "Layer tree silhouettes, vines, and small environmental details behind readable gameplay.";
            plan.effects = "Use a green palette, gentle ambient movement, and brief color changes at musical phrases.";
        }
        else if (contains(text, "neon") || contains(text, "cyber") || contains(text, "city")) {
            plan.theme = "Neon city";
            plan.decoration = "Build a repeating skyline with signs and foreground frames that guide attention toward upcoming jumps.";
            plan.effects = "Sync neon accents to the beat and use short pulses at transitions instead of constant flashing.";
        }
        else {
            plan.theme = "Original concept";
            plan.decoration = "Choose a limited palette and repeat a small set of shapes so the level feels cohesive without hiding hazards.";
            plan.effects = "Use restrained color pulses and section transitions that follow the music.";
        }

        if (contains(text, "easy") || contains(text, "beginner") || contains(text, "relax")) {
            plan.difficulty = "Easy";
            plan.gameplay = "Favor readable single jumps, generous landing space, and consistent timing. Introduce each obstacle pattern before varying it.";
            plan.pacing = "Keep a steady, forgiving rhythm with short rests between new patterns.";
        }
        else if (contains(text, "hard") || contains(text, "demon") || contains(text, "challenging")) {
            plan.difficulty = contains(text, "demon") ? "Demon (design target)" : "Hard";
            plan.gameplay = "Build challenge from repeatable patterns, clear transitions, and controlled speed changes. Avoid blind jumps and verify every landing.";
            plan.pacing = "Alternate demanding sections with brief recovery beats; increase complexity gradually rather than stacking surprises.";
        }
        else {
            plan.difficulty = "Normal";
            plan.gameplay = "Mix approachable jumps with occasional changes in spacing or timing. Signal every new mechanic before combining it.";
            plan.pacing = "Use a clear intro, gradual build, one memorable peak, and a short closing section.";
        }

        if (contains(text, "ship")) {
            plan.gameplay += " Add a short ship passage with broad corridors and clearly signposted entry and exit.";
        }
        if (contains(text, "wave")) {
            plan.gameplay += " If using wave, keep the corridor readable and introduce its required precision gradually.";
        }
        if (contains(text, "platformer")) {
            plan.gameplay += " For platformer, provide safe platforms, visible landing zones, and recovery space after hazards.";
        }

        return plan;
    }

    std::string formatPlan(DesignPlan const& plan) {
        return
            "THEME\n" + plan.theme +
            "\n\nDIFFICULTY TARGET\n" + plan.difficulty +
            "\n\nGAMEPLAY\n" + plan.gameplay +
            "\n\nDECORATION\n" + plan.decoration +
            "\n\nEFFECTS\n" + plan.effects +
            "\n\nPACING\n" + plan.pacing;
    }
}
