# Helper Bot AI

This repository now contains a Geode mod project scaffold based on the
Geode-maintained `template-mods` CMake layout.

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

The main-menu Helper Bot opens a design-brief form. With no endpoint credentials,
it produces an offline brief covering theme, difficulty target, gameplay,
decoration, effects, and pacing. Players can optionally enter an HTTPS
OpenAI-compatible chat-completions endpoint, model, and API key for a richer
brief. The API key is masked and used only for that request; it is not saved by
the mod. Prompts are sent only to the endpoint the player enters.

The current version generates design briefs, not native Geometry Dash object
layouts. A brief's difficulty is a design target and is not a verified rating.
