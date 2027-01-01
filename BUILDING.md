# Helper Bot AI

This repository contains a Geode mod project based on the Geode-maintained
`template-mods` CMake layout.

## Build

Install the Geode SDK for Geometry Dash 2.2091 and set `GEODE_SDK` to the SDK
directory, then configure and build with CMake:

```sh
cmake -B build -S .
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The GitHub Actions workflow uses Geode's official Docker build action for
Windows, macOS, iOS, and Android targets.

## Current assistant behavior

The main-menu Helper Bot opens a prompt form with separate **Build Level** and
**Design Brief** actions. Build Level creates a local cube-mode level draft with
obstacle spacing selected from easy, normal, or hard prompt keywords, then opens
the draft in Geometry Dash's editor. Save it from the editor to keep it. This
first generator does not add decoration or verify playability.

Design Brief works offline and covers theme, difficulty target, gameplay,
decoration, effects, and pacing. Players can optionally enter an HTTPS
OpenAI-compatible chat-completions endpoint, model, and API key. The API key is
masked and used only for that request; it is not saved by the mod. Prompts are
sent only to the endpoint the player enters. A brief's difficulty is a design
target, not a verified rating.
