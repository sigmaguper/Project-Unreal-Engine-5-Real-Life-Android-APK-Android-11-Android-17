# RealDrive implementation status

## Included in this repository

- Unreal Engine 5.4 C++ project descriptor and runtime module.
- A controllable third-person car pawn with acceleration, braking, steering, speed limiting and follow camera.
- Four simple waypoint-driven AI cars.
- Runtime-built greybox road, ground, roadside blocks and simple scenery using engine primitive meshes.
- Minimal speed/HUD overlay.
- Keyboard controls for editor testing.
- Conservative mobile rendering and scalability defaults.

## Important limitations

This is an early playable-code foundation, not a finished commercial game. The current vehicle is a primitive-mesh greybox; it does not contain a licensed car model, real wheel suspension, tire simulation, detailed materials, audio, traffic rules, save system, missions, map streaming or touch-screen UI. The AI follows a simple waypoint loop. The environment is generated from primitive meshes and is not a photorealistic city.

No APK has been built or device-tested by this repository update. A compatible Unreal Engine installation and Android SDK/NDK/JDK are required to package it. Android 11–17 compatibility must be verified by real builds and device testing.
