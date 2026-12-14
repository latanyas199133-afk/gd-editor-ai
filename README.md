# GD Editor AI v0.4.0

Target: Geometry Dash 2.2081, Android64 (Geode 5.11.2 or newer).

## Features
- Six in-editor construction patterns: platform, stairs, spike run, pillars, gap jumps, wave corridor.
- Prompt-based routing to the six patterns, plus one-tap pattern buttons.
- Unsupported prompts are reported instead of silently generating a default platform.
- Persistent local usage counters for pattern use and total generated objects.
- Fully offline pattern generation; no API token, network access, or cloud model.

This is an offline rule/pattern-based assistant, **not** a self-learning AI. It recognizes pattern keywords; it does not train a model or infer arbitrary instructions. Generated objects can be undone with the editor's Undo action.

## Build Android64
Push this repository to GitHub and run the **Build Android64 Geode mod** workflow. Download the `android64-geode-mod` artifact and copy the `.geode` file from it to the Geometry Dash mod folder.

Local build:

```sh
geode build -p android64
```

Official docs: https://docs.geode-sdk.org/
