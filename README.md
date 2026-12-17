# ShakeDrop 0.1.0

A Geode mod prototype for Geometry Dash on iOS.

## Intended interaction
- Shake the iPhone: menu elements enter a physics animation.
- Shake again: elements return to their saved transforms.
- Sensitivity, gravity, and bounce are configurable.

## Current status: source scaffold, NOT a compiled mod

This archive contains:
- Geode metadata and CMake project configuration.
- A small 2D physics core.
- An iOS Core Motion bridge.
- An initial Geode hook that starts motion updates from `MenuLayer`.

Important limitations:
1. This is not a ready-to-install `.geode` package.
2. It has not been compiled or tested against your exact Geode/Geometry Dash iOS binaries.
3. The first hook only starts the sensor from the main menu. It does not yet animate every menu element. Generic scene/layer coverage and safe UI-node filtering are the next implementation milestone.
4. The current motion bridge measures acceleration magnitude above the 1g baseline. Shake threshold debouncing and the second-shake reset state machine still need integration.
5. The SDK version in `mod.json` is a target baseline, not a confirmation that it matches your installed loader.

## Build requirements
A compatible Geode SDK and an iOS toolchain are required. The CMake project links Apple's CoreMotion and Foundation frameworks for iOS.

## Next milestone
Implement a scene-wide UI registry, snapshot/restore of node transforms, shake threshold/debounce, and per-node physics integration. Then compile and test on the target iOS Geometry Dash build.
