# GD Editor AI v0.5.0

Target: Geometry Dash 2.2081, Android64 (Geode 5.11.2 or newer).

## Features
- Seven in-editor construction patterns: platform, stairs, spike run, pillars, gap jumps, wave corridor, and tunnel.
- Prompt-based routing to supported patterns, plus one-tap pattern buttons.
- Unsupported prompts are reported instead of silently generating a default platform.
- Patterns are snapped near the current editor view, including after camera movement.
- Persistent local usage counters for each pattern and total generated objects, shown in the Stats menu.
- Fully offline pattern generation; no API token, network access, or cloud model.

This is an offline rule/pattern-based assistant, **not** a self-learning AI. It recognizes pattern keywords; it does not train a model or infer arbitrary instructions. Generated objects can be undone with the editor's Undo action.

## Build Android64
Push this repository to GitHub and run the **Build Android64 Geode mod** workflow. Download the `android64-geode-mod` artifact and copy the `.geode` file from it to the Geometry Dash mod folder.

Local build:

```sh
geode build -p android64
```

Official docs: https://docs.geode-sdk.org/
