# Project Unreal Engine 5: Real Life (Android)

An offline 3D driving game for Android, built with Unreal Engine 5. The project prioritizes believable visuals, responsive vehicle handling, AI opponents, and aggressive mobile optimization.

> **Development status:** Early project setup. This repository is not a finished game and does not contain a verified APK yet.

## Goals

- Offline single-player gameplay with AI-controlled opponents.
- Realistic-looking vehicles, roads, materials, lighting, and weather without expensive desktop-only rendering features.
- Touch controls designed for phones and tablets.
- Scalable graphics settings for a broad range of Android hardware.
- Android 11–17 compatibility as a target, subject to engine, SDK, device, and API validation.

## Visual and performance direction

The target is a grounded, convincing visual style: detailed vehicle materials, physically plausible lighting, carefully authored environments, good road surfaces, and restrained post-processing. The goal is not to reproduce Counter-Strike 2 or use its assets.

Mobile-first rendering decisions:
- Prefer baked or carefully limited dynamic lighting over Lumen.
- Do not require Nanite; use conventional meshes and LODs where they are more predictable on mobile.
- Use texture streaming, sensible texture budgets, mesh LODs, occlusion culling, and distance-based effects.
- Limit shadow distance and the number of shadow-casting lights.
- Use scalable reflections and restrained post-processing.
- Pool and budget AI/physics work; avoid unnecessary per-frame ticking.
- Provide Low / Medium / High presets and device-appropriate resolution scaling.

## Performance targets

Initial engineering targets, to be measured on real devices:
- Stable 30 FPS on supported entry-level devices.
- Optional 60 FPS on devices with sufficient GPU/CPU headroom.
- No promise of a specific frame rate until profiling on actual hardware.
- Avoid overheating and sustained thermal throttling by limiting expensive effects and load.

## Planned milestones

1. **Foundation:** Unreal project structure, gameplay module, input, Android configuration, and build documentation.
2. **Driving prototype:** Vehicle movement, camera, touch controls, and a test environment.
3. **Offline AI:** Waypoint-based opponents, race flow, and difficulty tuning.
4. **Visual pass:** Vehicle/environment materials, lighting, effects, and scalable quality settings.
5. **Optimization:** Profiling, LODs, memory budgets, CPU/GPU optimization, and thermal testing.
6. **Android validation:** Build and test on Android 11–17 devices, then publish verified APK artifacts.

## Building

A real Android package requires an installed Unreal Engine version with its matching Android toolchain (SDK/NDK/JDK) configured. GitHub Actions can automate builds only when a suitable runner has access to that licensed Unreal Engine installation and required toolchain.

The current CI workflow checks repository structure and project metadata. It **does not claim to compile Unreal Engine or produce an APK**.

## Repository layout

- `Source/` — game C++ source.
- `Config/` — Unreal and Android project configuration.
- `Docs/` — design, performance, and build notes.
- `.github/workflows/` — repository validation workflow.

## License and assets

No third-party game assets are included at this stage. Add only assets that you created or are licensed to use.
