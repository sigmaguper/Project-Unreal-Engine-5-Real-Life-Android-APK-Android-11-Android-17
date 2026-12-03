# Android packaging notes

The project is configured as an ARM64-first Unreal Engine project. The current Android settings are a starting point, not proof of device compatibility.

## Intended baseline

- Minimum Android API: 30 (Android 11).
- Current target SDK setting: 35, subject to the installed Unreal Engine 5.4 toolchain.
- ABI: ARM64.
- Intended test range: Android 11 through Android 17.

Android 13 is API 33. Android 17 is API 37. Supporting an OS version and targeting its SDK are different things: the minimum SDK controls the oldest installable Android version, while the target SDK controls the platform behavior level the app declares. Do not claim Android 17 validation until a compatible toolchain and physical-device tests have been completed.

## Required local setup

Install a supported Unreal Engine 5.4 build and the Android SDK, NDK, JDK and Gradle versions recommended by that exact Unreal release. Configure the SDK paths in Unreal Editor, generate project files, compile the C++ targets, then package an ARM64 build.

## GitHub Actions

The repository validation workflow does not build Unreal Engine or produce an APK. A real automated package job needs a trusted self-hosted runner with Unreal Engine installed and authorized, plus the Android toolchain and required environment configuration.
