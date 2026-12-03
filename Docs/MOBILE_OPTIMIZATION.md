# Mobile Optimization Guidelines

These are project constraints and starting points, not measured performance claims. Profile every major feature on target phones.

## Rendering

- Use the Mobile renderer path supported by the selected Unreal Engine version.
- Treat Lumen and hardware ray tracing as out of scope for the baseline Android renderer.
- Do not assume Nanite is available or beneficial on every target device.
- Prefer baked static lighting for static environments where practical.
- Limit dynamic lights, shadow-casting lights, translucency, and overdraw.
- Use LODs/HLODs, occlusion culling, and sensible view distances.
- Use texture streaming and platform-appropriate texture formats.
- Keep post-processing restrained; expose expensive effects as scalable settings.

## CPU and gameplay

- Avoid unnecessary Tick functions; use timers or event-driven updates where possible.
- Pool frequently spawned effects and objects.
- Limit active physics bodies and collision complexity.
- Update distant AI less frequently than nearby AI.
- Use simple collision meshes and avoid excessive overlap checks.
- Profile game thread, render thread, and task graph separately.

## Memory and thermal behavior

- Define texture, mesh, audio, and effect budgets before adding large content.
- Load route content in manageable chunks where appropriate.
- Test long sessions, not only short benchmark runs.
- Reduce resolution/effects when sustained performance drops.
- Do not force maximum clocks or disable thermal protections.

## Quality tiers

| Setting | Low | Medium | High |
|---|---|---|---|
| Resolution scale | Lower, adaptive | Balanced | Higher |
| Shadows | Short distance, low cost | Medium distance | Higher quality, capped distance |
| Effects | Minimal | Standard | Enhanced |
| Reflections | Simplified | Limited | Enhanced but capped |

Exact values must be established through device profiling.
