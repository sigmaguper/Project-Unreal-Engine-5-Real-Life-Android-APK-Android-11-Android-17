# Android Build and Compatibility

## Intended platform range

The project targets Android 11 through Android 17. Compatibility must be verified against the selected Unreal Engine release and its supported Android SDK, NDK, JDK, Gradle, and target API requirements.

Android 17 support must not be inferred merely from setting a manifest value. It requires a toolchain and engine version that support the relevant platform/API level, plus installation and runtime tests.

## Required build environment

- A supported Unreal Engine 5 installation.
- Android Studio/SDK components required by that Unreal Engine release.
- The exact NDK and JDK versions required by the engine.
- ARM64 Android packaging support.
- Sufficient disk space for the engine, intermediate files, and packaged output.

## GitHub Actions

GitHub-hosted runners do not come with a licensed Unreal Engine installation. A genuine APK build workflow therefore requires a self-hosted runner or other authorized build machine with Unreal Engine and the Android toolchain installed.

Never put Epic account credentials, signing keys, keystores, or passwords in source files. Use protected repository secrets on a trusted runner when signing is configured.

## Release checklist

- [ ] Project opens in the declared Unreal Engine version.
- [ ] Android toolchain passes Unreal's SDK validation.
- [ ] Development APK builds successfully.
- [ ] APK installs on Android 11.
- [ ] APK installs and launches on each supported newer Android test version.
- [ ] Touch input, audio, suspend/resume, and storage behavior are tested.
- [ ] Long-session performance and thermal behavior are profiled.
- [ ] Shipping build is tested before publishing.
