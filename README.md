# GD Editor AI v0.3.0

Target: Geometry Dash 2.2081, Android64 (Geode 5.11.2 or newer).

## Features
- Six in-editor construction patterns: platform, stairs, spike run, pillars, gap jumps, wave corridor.
- Main AI button and secondary pattern menu.
- Persistent local usage counters for pattern use and total generated objects.
- Fully offline pattern generation; no API token, network access, or cloud model.

This is an offline rule/pattern-based assistant, **not** a self-learning AI. It does not train a model or infer arbitrary instructions.

## Build Android64
Push this repository to GitHub and run the **Build Android64 Geode mod** workflow. Download the `android64-geode-mod` artifact and copy the `.geode` file from it to the Geometry Dash mod folder.

Local build:

```sh
geode build -p android64
```

Official docs: https://docs.geode-sdk.org/
