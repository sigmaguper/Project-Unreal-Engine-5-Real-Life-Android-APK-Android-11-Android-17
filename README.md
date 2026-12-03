# PROJECT UNREAL ENGINE 5: REAL LIFE — ANDROID

<div align="center">

**A realistic-looking, mobile-first offline driving experience**

**Unreal Engine 5 · Android 11–17 target · Offline gameplay · AI opponents · Performance-first rendering**

[English](#english) · [简体中文](#简体中文) · [日本語](#日本語) · [Русский](#русский)

</div>

> **Project status / 状态 / 状態 / Статус:** Early development. A first C++ gameplay foundation is now in the repository, including a drivable greybox car, waypoint AI traffic, a generated test road and a basic HUD. This is not a finished game. The images below are third-party visual references, not screenshots of this project. No verified APK is available yet.

---

## VISUAL DIRECTION / 视觉方向 / ビジュアル方針 / ВИЗУАЛЬНОЕ НАПРАВЛЕНИЕ

The intended look is grounded, believable and detailed: realistic vehicle proportions, convincing materials, natural lighting, roads with visible surface character, and environments that feel like real places. These examples illustrate the visual ambition only. The final result will depend on original assets, mobile rendering constraints, profiling, and the capabilities of tested devices.

### Reference gallery

<p align="center">
  <img src="https://mir-s3-cdn-cf.behance.net/project_modules/hd/b12158191834687.65d27fa909f05.png" alt="Third-party Unreal Engine automotive visual reference: sports car on a forest road" width="32%" />
  <img src="https://mir-s3-cdn-cf.behance.net/project_modules/1400/91a02e199895399.6658fe9c70da0.jpg" alt="Third-party Unreal Engine automotive visual reference: car on a wet city street" width="32%" />
  <img src="https://cdn.dribbble.com/userupload/4838914/file/original-651c11c4f505295e52b1a523a41de6a7.jpeg" alt="Third-party driving-game visual reference: car on a snowy mountain road" width="32%" />
</p>

<sub>These images are external visual references hosted by their respective creators/platforms. They are not project assets, do not imply endorsement, and are not evidence of the game's current graphics. All rights remain with their respective owners. They are included to communicate the desired atmosphere and quality direction.</sub>

---

<a id="english"></a>
# ENGLISH

## 1. Project overview

**Project Unreal Engine 5: Real Life** is a planned offline 3D driving game for Android. The project aims to combine a convincing, realistic visual style with responsive vehicle handling and carefully controlled performance on mobile hardware.

The experience is intended to feel like driving in a believable world rather than moving through a collection of abstract racing-game objects. Roads should have convincing materials and markings; vehicles should have coherent proportions and readable details; lighting should support the scene instead of overwhelming it with expensive effects.

The project takes inspiration from the visual standards of high-end PC and console games, including the material quality and environmental presentation seen in modern realistic games. It does not aim to copy Counter-Strike 2, any other game, its maps, assets, interface, branding, or proprietary content. The target is an original driving experience designed around Android limitations from the beginning.

## 2. Core gameplay vision

- Offline single-player gameplay. A network connection should not be required for the core driving experience.
- AI-controlled opponents that follow routes, react to the player's position, manage speed, and gradually gain more advanced passing and obstacle-awareness behavior.
- Vehicle selection and route selection as the project expands.
- A driving camera with configurable follow distance, smoothing, and optional alternate views.
- A race flow with start, active race, finish, and results.
- Mobile-first menus, pause controls, and graphics settings.
- A design that can grow into additional routes, vehicles, weather conditions, and gameplay modes without requiring a complete rewrite.

## 3. Visual quality goals

The desired visual direction is realistic but practical for a phone:

**Vehicles:** believable body proportions, carefully authored paint, glass, rubber and metal materials, detailed lights, wheels, brake components, and readable interior/exterior silhouettes. Reflections should be controlled and scaled to the device.

**Roads:** asphalt with restrained roughness variation, road markings, curbs, barriers, signs, believable road edges, and surface transitions. Road detail should remain readable at driving speed without excessive texture memory or shader cost.

**Environments:** coherent streets, roadside vegetation, buildings, fences, bridges, terrain, and background scenery. Objects should use appropriate levels of detail and visibility ranges.

**Lighting:** natural daylight is the first visual target. Night and wet-road conditions may be explored later. Static environments should use baked lighting where practical; dynamic lights and shadows must be budgeted carefully.

**Weather and atmosphere:** optional rain, fog, cloud cover, and wet-surface presentation may be added after the base scene is stable. These effects must not become a performance requirement for the core game.

**Presentation:** restrained motion blur, camera shake, bloom, and depth effects. Visual effects must never make driving information difficult to read.

## 4. Mobile-first optimization strategy

High visual quality is useful only if the game remains playable. Optimization is a design constraint, not a final cleanup task.

- Use mesh LODs, sensible view distances, occlusion culling, and HLOD where appropriate.
- Use texture streaming and platform-appropriate texture formats.
- Keep material complexity, transparency, overdraw, and shader permutations under control.
- Limit dynamic lights and shadow-casting lights; cap shadow distance.
- Prefer baked lighting for static geometry when it provides a good result.
- Treat Lumen, hardware ray tracing, and desktop-grade rendering features as outside the baseline Android requirements unless a specific tested device and engine configuration prove otherwise.
- Do not make Nanite a mandatory dependency. Use conventional meshes and LODs when they are more predictable on the target mobile renderer.
- Avoid unnecessary per-frame Tick work. Prefer events, timers, and staggered updates.
- Pool frequently spawned effects and objects.
- Keep collision geometry simple and limit active physics bodies.
- Update distant AI less frequently than nearby AI.
- Profile CPU, GPU, memory, loading, battery use, and sustained thermal behavior on real devices.

### Initial performance targets

These are engineering goals, not measured or guaranteed results:

- A 30 FPS target on supported lower-end devices, subject to testing.
- Optional 60 FPS on devices with enough CPU and GPU headroom.
- Scalable Low, Medium, and High quality presets.
- Resolution scaling and adjustable effects.
- Stable long-session behavior without deliberately bypassing device thermal protections.

## 5. Android platform and SDK targets

The intended compatibility range is **Android 11 through Android 17**. The minimum Android version and the SDK used to compile or target the app are different settings.

| Android version | API level | Project intention |
|---|---:|---|
| Android 11 | 30 | Minimum OS target for compatibility testing |
| Android 12 | 31–32 | Compatibility testing |
| Android 13 | 33 | Android 13 SDK/API 33 validation |
| Android 14 | 34 | Compatibility testing |
| Android 15 | 35 | Compatibility testing |
| Android 16 | 36 | Compatibility testing |
| Android 17 | 37 | Android 17 SDK/API 37 validation |

The Android 13 platform corresponds to API level 33. Android 17 corresponds to API level 37. The Android 17 SDK setup guidance uses compileSdk 37 and targetSdk 37. The final Unreal Engine version and Android toolchain must support the selected SDK before those values are used in a real package.

**Important distinction:** setting an SDK number does not prove compatibility. Android 11–17 support must be verified through successful packaging, installation, launch, gameplay, input, audio, suspend/resume, and long-session tests on representative devices or emulators. Unreal Engine's supported SDK/NDK/JDK versions must be followed; do not force an unsupported toolchain version.

## 6. Controls and accessibility

The intended mobile control scheme includes on-screen steering, throttle, and brake controls. Button size and placement should be adjustable. Steering sensitivity and optional driving assists should help make the game usable across different screen sizes and touch preferences.

Tilt steering may be evaluated as an optional control method, but it should not be required. The pause menu and graphics settings must remain accessible during gameplay.

## 7. AI and vehicle simulation

The first AI implementation should use route waypoints, look-ahead steering, target speeds, and simple lane choices. More advanced behaviors such as overtaking, obstacle awareness, and difficulty adaptation should be added only after the basic driving loop is reliable.

Vehicle handling should balance believable acceleration, braking, traction, and suspension response with stable mobile performance. A full professional racing simulator tire model is not a requirement for the first playable prototype. Physics complexity must be justified by measurable improvements to gameplay.

## 8. Development roadmap

1. Establish the Unreal project, module structure, input configuration, and Android build settings.
2. Implement a controllable vehicle and a basic test route.
3. Add mobile touch controls and camera behavior.
4. Implement offline AI opponents and race-state logic.
5. Create original vehicle, road, and environment assets or integrate assets with verified licenses.
6. Establish visual quality tiers and device-specific scalability.
7. Profile CPU, GPU, memory, loading, and thermal behavior.
8. Build and validate Android packages across the intended OS range.
9. Publish an APK only after a real build and installation tests succeed.

## 9. Build environment and CI

A genuine Unreal Engine Android build requires a compatible Unreal Engine installation and the exact Android SDK, NDK, JDK, Gradle, and platform configuration required by that engine version.

GitHub Actions does not automatically provide a licensed Unreal Engine installation. A future APK workflow therefore needs an authorized self-hosted runner or another build machine with Unreal Engine and the Android toolchain already configured. Secrets, signing keys, and keystores must never be committed to the repository.

The current repository validation workflow checks documentation and repository hygiene. It does not compile Unreal Engine, package the game, or create an APK.

## 10. Current status and contribution rules

This repository currently contains project documentation and a lightweight repository-check workflow. Gameplay code, production assets, a complete Unreal project, and a verified APK are not yet present.

Use original work or assets with licenses that explicitly allow the intended use. Do not copy commercial game assets, maps, music, branding, or UI. Keep build outputs, generated Unreal folders, signing files, and private credentials out of version control.

---

<a id="简体中文"></a>
# 简体中文

## 1. 项目概述

**Project Unreal Engine 5: Real Life** 是一款计划面向 Android 平台开发的离线 3D 驾驶游戏。项目希望在移动设备上实现可信、细致的视觉效果，同时提供响应自然的车辆操控，并严格控制 CPU、GPU、内存和发热。

游戏希望呈现一个具有真实感的驾驶环境，而不是由抽象赛道物件组成的场景。道路材质和标线应当自然，车辆比例和细节应当合理，光照应当服务于画面，而不是依赖大量昂贵的特效。

项目参考高品质 PC 和主机游戏的视觉表现，但不会复制 Counter-Strike 2 或其他游戏的地图、素材、界面、品牌和专有内容。最终目标是打造一款从设计之初就考虑 Android 性能限制的原创驾驶游戏。

## 2. 核心玩法方向

- 离线单人游戏，核心驾驶体验不依赖网络连接。
- AI 对手能够沿路线行驶、判断玩家位置、控制速度，并逐步加入超车和障碍物感知行为。
- 随着开发推进，加入车辆选择和路线选择。
- 提供可调整跟随距离、平滑程度和视角的驾驶摄像机。
- 包含比赛开始、比赛进行、终点和结果展示流程。
- 菜单、暂停界面和画质设置优先适配手机屏幕。
- 项目结构应支持未来增加路线、车辆、天气和玩法，而不必完全重写。

## 3. 画面质量目标

目标是实现可信的写实风格，同时适合手机运行。

**车辆：** 合理的车身比例、车漆、玻璃、橡胶和金属材质，细致的灯光、车轮和制动部件。反射效果需要根据设备性能进行控制。

**道路：** 沥青表面、适度的粗糙度变化、道路标线、路缘、护栏、交通标志以及自然的路面过渡。道路细节应当在驾驶速度下清晰可辨，同时避免过高的纹理内存和着色器开销。

**环境：** 城市街道、路边植物、建筑、围栏、桥梁、地形和远景应当保持统一的比例与风格。场景物体需要使用合理的细节层级和可见距离。

**光照：** 首先实现自然日光效果。夜景和湿润路面可以在基础场景稳定后加入。静态环境尽可能使用烘焙光照，动态光源和阴影必须严格控制预算。

**天气：** 雨、雾、云层和湿路面效果属于后续扩展内容，不能成为基础游戏运行的必要条件。

**画面表现：** 运动模糊、镜头抖动、泛光和景深应当适度，不能影响玩家判断道路和车辆状态。

## 4. 移动端优化策略

高画质只有在游戏保持流畅时才有意义。优化必须从项目设计阶段开始。

- 使用网格体 LOD、合理的视距、遮挡剔除，以及适用情况下的 HLOD。
- 使用纹理流送和适合移动平台的纹理格式。
- 控制材质复杂度、透明效果、过度绘制和着色器变体数量。
- 限制动态光源和投射阴影的光源，并控制阴影距离。
- 在效果合适时优先使用静态烘焙光照。
- Lumen、硬件光线追踪和桌面级渲染功能不属于基础 Android 配置的强制要求，除非经过特定设备和引擎配置验证。
- 不将 Nanite 设为强制依赖；在移动渲染器上，传统网格体和 LOD 可能更加稳定。
- 避免不必要的逐帧 Tick，优先使用事件、计时器和分批更新。
- 对频繁生成的特效和对象使用对象池。
- 保持碰撞体简单，并限制同时参与物理模拟的对象数量。
- 远处 AI 的更新频率应低于附近 AI。
- 在真实设备上测试 CPU、GPU、内存、加载速度、电量消耗和长时间运行时的温度表现。

### 初始性能目标

以下内容是开发目标，不是已经测得或保证的结果：

- 在经过验证的入门级设备上以 30 FPS 为目标。
- 在 CPU 和 GPU 性能充足的设备上提供可选 60 FPS。
- 提供低、中、高画质预设。
- 支持分辨率缩放和特效调节。
- 长时间运行时保持稳定，不通过关闭设备温控保护来换取性能。

## 5. Android 系统与 SDK 目标

项目计划支持 **Android 11 至 Android 17**。最低系统版本与编译或目标 SDK 是不同的设置。

| Android 版本 | API 等级 | 项目计划 |
|---|---:|---|
| Android 11 | 30 | 最低系统兼容性测试目标 |
| Android 12 | 31–32 | 兼容性测试 |
| Android 13 | 33 | Android 13 SDK/API 33 验证 |
| Android 14 | 34 | 兼容性测试 |
| Android 15 | 35 | 兼容性测试 |
| Android 16 | 36 | 兼容性测试 |
| Android 17 | 37 | Android 17 SDK/API 37 验证 |

Android 13 对应 API 33，Android 17 对应 API 37。Android 17 SDK 配置指南使用 compileSdk 37 和 targetSdk 37。实际打包前，必须确认所选 Unreal Engine 版本及其 Android 工具链支持对应 SDK。

**重要区别：** 设置 SDK 数字并不代表已经完成兼容性验证。必须在代表性设备或模拟器上实际测试打包、安装、启动、游戏流程、触控、音频、挂起与恢复，以及长时间运行。必须遵循 Unreal Engine 指定的 SDK、NDK 和 JDK 版本，不能强行使用不受支持的工具链。

## 6. 操作方式与易用性

计划采用屏幕方向控制、油门和刹车按钮。按钮尺寸和位置应当可以调整，并提供转向灵敏度和可选驾驶辅助，以适应不同屏幕和操作习惯。

陀螺仪转向可以作为可选方案评估，但不能成为必需操作方式。玩家在驾驶过程中应当能够随时打开暂停菜单和画质设置。

## 7. AI 与车辆模拟

第一阶段 AI 使用路线航点、前瞻转向、目标速度和简单车道选择。超车、障碍物感知和难度自适应等复杂行为，应当在基础驾驶循环稳定后再加入。

车辆操控需要平衡加速、制动、抓地力和悬架反馈，同时保证移动设备上的稳定性能。首个可玩版本不要求达到专业赛车模拟器级别的轮胎模型。只有在能够带来明确玩法收益时，才增加物理模拟复杂度。

## 8. 开发路线图

1. 建立 Unreal 项目、模块结构、输入配置和 Android 构建设置。
2. 实现可操控车辆和基础测试路线。
3. 加入触屏控制和摄像机行为。
4. 实现离线 AI 对手和比赛状态逻辑。
5. 创建原创车辆、道路和环境素材，或使用许可证明确允许项目用途的素材。
6. 建立画质等级和设备适配配置。
7. 分析 CPU、GPU、内存、加载和温度表现。
8. 在目标 Android 系统范围内构建并验证安装包。
9. 只有在真实构建和安装测试成功后才发布 APK。

## 9. 构建环境与持续集成

真正的 Unreal Engine Android 构建需要兼容的 Unreal Engine 安装，以及该引擎版本所要求的 Android SDK、NDK、JDK、Gradle 和平台配置。

GitHub Actions 不会自动提供已授权的 Unreal Engine 安装。因此，未来的 APK 工作流需要授权的自托管 Runner，或已经配置 Unreal Engine 和 Android 工具链的构建机器。密钥、签名文件和 keystore 绝不能提交到仓库。

当前仓库检查工作流只检查文档和仓库文件规范，不会编译 Unreal Engine、打包游戏或生成 APK。

## 10. 当前状态与素材规则

目前仓库包含项目文档和轻量级仓库检查工作流。游戏逻辑代码、正式素材、完整 Unreal 项目和经过验证的 APK 尚未提交。

只能使用原创作品或许可证明确允许预期用途的素材。不得复制商业游戏的素材、地图、音乐、品牌或界面。构建输出、Unreal 自动生成目录、签名文件和私人凭据不得提交到版本控制。

---

<a id="日本語"></a>
# 日本語

## 1. プロジェクト概要

**Project Unreal Engine 5: Real Life** は、Android 向けに開発を予定しているオフライン 3D ドライビングゲームです。現実感のあるビジュアル、自然で反応の良い車両操作、そしてモバイル端末での安定したパフォーマンスを両立することを目指します。

抽象的なレース用オブジェクトを並べた世界ではなく、実際に運転しているように感じられる環境を目標とします。道路の材質や標示、車両のプロポーション、光の表現を丁寧に作り込み、高負荷なエフェクトに頼りすぎない設計にします。

高品質な PC・コンソールゲームのビジュアル表現を参考にしますが、Counter-Strike 2 やその他のゲームのマップ、素材、UI、ブランド、独自コンテンツを複製することはありません。Android の制約を最初から考慮したオリジナルのドライビング体験を開発します。

## 2. 基本ゲームプレイ

- オフラインのシングルプレイ。基本的な運転にはネットワーク接続を必要としません。
- ルートを走行し、プレイヤーの位置を考慮して速度を調整する AI 対戦車。開発の進行に応じて追い越しや障害物への対応を追加します。
- 将来的な車両選択とルート選択。
- 追従距離、カメラの滑らかさ、視点を調整できるドライビングカメラ。
- レース開始、走行中、ゴール、結果表示の流れ。
- スマートフォンの画面に合わせたメニュー、一時停止画面、画質設定。
- ルート、車両、天候、ゲームモードを追加しやすい構造。

## 3. ビジュアル品質の目標

目標は、スマートフォンで動作する現実的なビジュアルです。

**車両：** 自然な車体比率、塗装、ガラス、ゴム、金属の材質、ライト、ホイール、ブレーキ部品を丁寧に表現します。反射表現は端末の性能に合わせて制御します。

**道路：** アスファルトの質感、適度な粗さの変化、道路標示、縁石、ガードレール、標識、自然な路面のつながりを表現します。走行中にも道路の情報が読み取れるようにしながら、テクスチャメモリやシェーダー負荷を抑えます。

**環境：** 街路、沿道の植生、建物、フェンス、橋、地形、遠景のスケールと雰囲気を統一します。オブジェクトには適切な LOD と表示距離を設定します。

**ライティング：** 最初は自然な昼間の光を目標にします。夜間や濡れた路面は基本環境が安定してから追加します。静的な環境には可能な範囲でベイク済みライティングを使用し、動的ライトと影の数を制限します。

**天候：** 雨、霧、雲、濡れた路面の表現は後続の拡張要素です。基本ゲームの動作に不可欠な負荷にしてはいけません。

**画面効果：** モーションブラー、カメラシェイク、ブルーム、被写界深度は控えめにし、運転に必要な情報を見えにくくしないようにします。

## 4. モバイル向け最適化

高画質でも、快適に遊べなければ意味がありません。最適化は最後の作業ではなく、設計段階からの必須条件です。

- メッシュ LOD、適切な描画距離、オクルージョンカリング、必要に応じた HLOD を使用します。
- テクスチャストリーミングとモバイル向けのテクスチャ形式を使用します。
- マテリアルの複雑さ、透過、オーバードロー、シェーダーバリエーションを管理します。
- 動的ライトと影を落とすライトの数を制限し、影の描画距離を抑えます。
- 効果が十分な場合は静的なベイク済みライティングを優先します。
- Lumen、ハードウェアレイトレーシング、デスクトップ向け描画機能は、特定の端末とエンジン構成で検証されない限り、Android の基本要件に含めません。
- Nanite を必須依存にしません。モバイルレンダラーで安定する場合は従来型メッシュと LOD を使用します。
- 不要な毎フレーム Tick を避け、イベント、タイマー、分散更新を利用します。
- 頻繁に生成するエフェクトやオブジェクトにはプールを使用します。
- コリジョン形状を簡潔にし、同時に物理計算するオブジェクト数を制限します。
- 遠距離の AI は近距離の AI より低い頻度で更新します。
- 実機で CPU、GPU、メモリ、ロード時間、バッテリー、長時間プレイ時の温度を計測します。

### 初期パフォーマンス目標

以下は開発目標であり、実測済みまたは保証された結果ではありません。

- 対応する低価格帯端末で 30 FPS を目標にします。
- CPU と GPU に余裕のある端末では 60 FPS を選択可能にします。
- Low / Medium / High の画質プリセットを用意します。
- 解像度スケーリングとエフェクト調整に対応します。
- 端末の温度保護機能を無効にせず、長時間プレイ時の安定性を重視します。

## 5. Android バージョンと SDK の目標

対象範囲は **Android 11 から Android 17** です。最低対応 OS と、コンパイルやターゲットに使用する SDK は別の設定です。

| Android バージョン | API レベル | プロジェクトの方針 |
|---|---:|---|
| Android 11 | 30 | 最低 OS の互換性テスト対象 |
| Android 12 | 31–32 | 互換性テスト |
| Android 13 | 33 | Android 13 SDK/API 33 の検証 |
| Android 14 | 34 | 互換性テスト |
| Android 15 | 35 | 互換性テスト |
| Android 16 | 36 | 互換性テスト |
| Android 17 | 37 | Android 17 SDK/API 37 の検証 |

Android 13 は API 33、Android 17 は API 37 に対応します。Android 17 SDK の設定ガイドでは compileSdk 37 と targetSdk 37 が使用されています。実際のパッケージ作成前に、選択した Unreal Engine のバージョンと Android ツールチェーンが対象 SDK に対応していることを確認する必要があります。

**重要：** SDK の数値を設定しただけでは互換性の証明になりません。実機または代表的なエミュレーターで、パッケージ作成、インストール、起動、ゲームプレイ、タッチ操作、音声、一時停止と復帰、長時間動作をテストする必要があります。Unreal Engine が指定する SDK、NDK、JDK のバージョンに従い、未対応のツールチェーンを無理に使用しないでください。

## 6. 操作とアクセシビリティ

画面上のステアリング、アクセル、ブレーキ操作を予定しています。ボタンのサイズと配置は調整可能にし、ステアリング感度や運転アシストも用意します。

ジャイロ操作は任意の選択肢として検討できますが、必須にはしません。走行中でも一時停止メニューと画質設定にアクセスできるようにします。

## 7. AI と車両シミュレーション

最初の AI はルートのウェイポイント、先読みステアリング、目標速度、簡単なレーン選択を使用します。追い越し、障害物への対応、難易度調整は基本的な走行が安定してから追加します。

車両の加速、ブレーキ、グリップ、サスペンションの反応を自然に感じられるようにしながら、モバイル端末での安定性を保ちます。最初のプレイ可能な試作に、プロ向けレーシングシミュレーターと同等のタイヤモデルは必要ありません。物理計算の複雑さは、ゲームプレイ上の明確な効果がある場合にのみ増やします。

## 8. 開発ロードマップ

1. Unreal プロジェクト、モジュール構成、入力設定、Android ビルド設定を整備します。
2. 操作可能な車両と基本テストコースを実装します。
3. タッチ操作とカメラ挙動を追加します。
4. オフライン AI とレース状態管理を実装します。
5. オリジナルの車両、道路、環境アセットを制作するか、利用条件が確認できるアセットを導入します。
6. 画質プリセットと端末別のスケーラビリティを整備します。
7. CPU、GPU、メモリ、ロード、温度を計測します。
8. 対象 Android バージョンでパッケージを作成し、検証します。
9. 実際のビルドとインストールテストが成功した後にのみ APK を公開します。

## 9. ビルド環境と CI

Unreal Engine の Android ビルドには、対応する Unreal Engine のインストールと、そのバージョンが要求する Android SDK、NDK、JDK、Gradle、プラットフォーム設定が必要です。

GitHub Actions には、ライセンス済みの Unreal Engine が自動的に用意されているわけではありません。将来 APK をビルドするには、Unreal Engine と Android ツールチェーンを設定済みの認可されたセルフホスト Runner またはビルドマシンが必要です。認証情報、署名鍵、keystore をリポジトリにコミットしてはいけません。

現在のリポジトリ検証ワークフローは、ドキュメントとファイル構成を確認するだけです。Unreal Engine のコンパイル、ゲームのパッケージ化、APK の生成は行いません。

## 10. 現在の状態とアセットのルール

現在のリポジトリにはプロジェクト文書と軽量なリポジトリ検証ワークフローがあります。ゲームプレイのコード、製品用アセット、完全な Unreal プロジェクト、検証済み APK はまだ含まれていません。

オリジナル作品、または予定する用途を明確に許可するライセンスのアセットのみを使用します。商用ゲームのアセット、マップ、音楽、ブランド、UI をコピーしないでください。ビルド出力、Unreal の生成フォルダー、署名ファイル、秘密情報をバージョン管理に含めないでください。

---

<a id="русский"></a>
# РУССКИЙ

## 1. О проекте

**Project Unreal Engine 5: Real Life** — планируемая офлайн-игра с трёхмерным вождением для Android. Главная задача проекта — совместить убедительную реалистичную графику, отзывчивое управление автомобилем и строгую оптимизацию под мобильное железо.

Игра должна создавать ощущение поездки по правдоподобному миру, а не по набору условных игровых декораций. Дороги должны иметь реалистичные материалы и разметку, автомобили — правильные пропорции и заметные детали, а освещение — подчёркивать сцену, не перегружая устройство дорогими эффектами.

В качестве ориентира рассматривается визуальный уровень современных высококачественных игр для ПК и консолей. При этом проект не копирует Counter-Strike 2 или другие игры, их карты, модели, интерфейсы, брендинг или закрытые материалы. Цель — создать самостоятельную игру про вождение, изначально рассчитанную на ограничения Android.

## 2. Основная концепция игрового процесса

- Полностью офлайн-режим для одного игрока. Для основной поездки не должно требоваться подключение к интернету.
- Боты-соперники, которые следуют маршруту, учитывают положение игрока и регулируют скорость. Позже планируется добавить обгоны и реакцию на препятствия.
- Выбор автомобилей и маршрутов по мере развития проекта.
- Камера преследования с настройкой дистанции, плавности и дополнительных ракурсов.
- Полный цикл заезда: старт, гонка, финиш и результаты.
- Меню, пауза и настройки графики, адаптированные под сенсорные экраны.
- Архитектура, позволяющая добавлять новые трассы, автомобили, погодные условия и режимы без полного переписывания проекта.

## 3. Цели по качеству графики

Нужен реалистичный визуальный стиль, который остаётся практичным для смартфонов.

**Автомобили:** правдоподобные пропорции кузова, качественные материалы краски, стекла, резины и металла, детализированные фары, колёса и тормозные элементы. Отражения должны масштабироваться в зависимости от возможностей устройства.

**Дороги:** асфальт с умеренными вариациями шероховатости, дорожная разметка, бордюры, ограждения, знаки и естественные переходы покрытия. Детали должны оставаться читаемыми на скорости, но не съедать чрезмерное количество видеопамяти.

**Окружение:** улицы, растительность вдоль дороги, здания, заборы, мосты, рельеф и дальний план. Для объектов должны использоваться подходящие уровни детализации и дистанции отображения.

**Освещение:** первая цель — естественный дневной свет. Ночь и мокрый асфальт можно добавить после стабилизации базовой сцены. Для статического окружения по возможности используется запечённое освещение, а динамические источники света и тени строго ограничиваются.

**Погода:** дождь, туман, облачность и мокрая поверхность рассматриваются как последующие улучшения. Они не должны быть обязательными для базовой версии игры.

**Постобработка:** размытие в движении, тряска камеры, свечение и глубина резкости должны применяться умеренно. Эффекты не должны мешать восприятию дороги и автомобиля.

## 4. Стратегия мобильной оптимизации

Красивая графика не имеет смысла, если игра тормозит. Оптимизация закладывается с самого начала, а не оставляется на последний этап.

- Использовать LOD моделей, разумную дальность прорисовки, отсечение невидимых объектов и HLOD там, где это оправдано.
- Применять потоковую загрузку текстур и форматы, подходящие для мобильных устройств.
- Контролировать сложность материалов, прозрачность, overdraw и количество вариантов шейдеров.
- Ограничивать динамические источники света и количество источников, отбрасывающих тени.
- Для статического окружения предпочитать запечённое освещение, если оно даёт достаточное качество.
- Не делать Lumen, аппаратную трассировку лучей и настольные эффекты обязательными для базовой Android-версии.
- Не делать Nanite обязательной зависимостью. Обычные меши и LOD могут быть предсказуемее на мобильном рендерере.
- Не использовать лишний Tick каждый кадр. Предпочитать события, таймеры и обновления по расписанию.
- Переиспользовать часто создаваемые эффекты и объекты через пулы.
- Упрощать коллизии и ограничивать количество активных физических объектов.
- Обновлять логику дальних ботов реже, чем логику ближайших.
- Проверять CPU, GPU, память, загрузку, расход батареи и нагрев при длительной игре на реальных устройствах.

### Начальные цели производительности

Это инженерные ориентиры, а не измеренные или гарантированные показатели:

- Цель — 30 FPS на поддерживаемых устройствах начального уровня после тестирования.
- Опциональные 60 FPS на устройствах с достаточным запасом CPU и GPU.
- Пресеты графики Low / Medium / High.
- Масштабирование разрешения и настройка эффектов.
- Стабильная работа при длительных сессиях без отключения системной термозащиты.

## 5. Поддержка Android и SDK

Планируемый диапазон совместимости — **Android 11–17**. Минимальная версия операционной системы и SDK, с которым компилируется или на который нацелено приложение, — разные параметры.

| Версия Android | Уровень API | План проекта |
|---|---:|---|
| Android 11 | 30 | Минимальная версия для проверки совместимости |
| Android 12 | 31–32 | Проверка совместимости |
| Android 13 | 33 | Проверка Android 13 SDK/API 33 |
| Android 14 | 34 | Проверка совместимости |
| Android 15 | 35 | Проверка совместимости |
| Android 16 | 36 | Проверка совместимости |
| Android 17 | 37 | Проверка Android 17 SDK/API 37 |

Android 13 соответствует API 33, Android 17 — API 37. В руководстве Google по настройке Android 17 SDK указаны compileSdk 37 и targetSdk 37. Перед реальной сборкой необходимо проверить, что выбранная версия Unreal Engine и её Android-инструментарий поддерживают нужный SDK.

**Важное уточнение:** указание номера SDK не доказывает совместимость. Необходимо реально собрать приложение и проверить установку, запуск, игровой процесс, сенсорное управление, звук, сворачивание и восстановление, а также длительную работу на репрезентативных устройствах или эмуляторах. Нужно соблюдать версии SDK, NDK и JDK, рекомендованные выбранной версией Unreal Engine, а не принудительно подключать неподдерживаемые инструменты.

## 6. Управление и удобство

Планируется сенсорное управление с кнопками поворота, газа и тормоза. Размер и расположение кнопок должны настраиваться. Также предусматриваются регулировка чувствительности руля и дополнительные помощники вождения.

Управление наклоном устройства можно рассмотреть как необязательный вариант, но оно не должно быть обязательным. Меню паузы и настройки графики должны оставаться доступными во время игры.

## 7. Боты и физика автомобилей

Первая версия AI будет использовать контрольные точки маршрута, прогнозирование поворота, целевую скорость и простейший выбор полосы. Обгоны, реакцию на препятствия и адаптацию сложности следует добавлять после того, как базовая система вождения станет стабильной.

Физика автомобиля должна правдоподобно передавать разгон, торможение, сцепление с дорогой и работу подвески, но не перегружать мобильное устройство. Для первого играбельного прототипа не требуется модель шин профессионального гоночного симулятора. Усложнять физику следует только тогда, когда это действительно улучшает игровой процесс.

## 8. План разработки

1. Подготовить структуру Unreal-проекта, игровые модули, ввод и Android-конфигурацию.
2. Реализовать управляемый автомобиль и базовую тестовую трассу.
3. Добавить сенсорное управление и поведение камеры.
4. Реализовать офлайн-ботов и логику гоночного режима.
5. Создать оригинальные модели автомобилей, дороги и окружение либо подключить материалы с проверенными лицензиями.
6. Настроить уровни графики и масштабирование под разные устройства.
7. Профилировать CPU, GPU, память, загрузку и нагрев.
8. Собрать и проверить Android-пакеты на целевых версиях ОС.
9. Публиковать APK только после реальной сборки и успешных тестов установки.

## 9. Среда сборки и CI

Для настоящей Android-сборки Unreal Engine необходима совместимая установка Unreal Engine и соответствующие ей версии Android SDK, NDK, JDK, Gradle и платформенных инструментов.

GitHub Actions не предоставляет автоматически установленный и лицензированный Unreal Engine. Поэтому для будущей сборки APK потребуется авторизованный self-hosted runner или другая машина, на которой уже настроены Unreal Engine и Android toolchain. Пароли, ключи подписи и keystore нельзя добавлять в репозиторий.

Текущий workflow проверяет документацию и структуру репозитория. Он не компилирует Unreal Engine, не упаковывает игру и не создаёт APK.

## 10. Текущее состояние и правила использования материалов

Сейчас репозиторий содержит документацию проекта и лёгкий workflow проверки файлов. Игровой C++-код, финальные игровые материалы, полноценный Unreal-проект и проверенный APK пока не добавлены.

Следует использовать только собственные материалы или ресурсы с лицензиями, явно разрешающими нужное использование. Нельзя копировать материалы коммерческих игр, карты, музыку, брендинг или интерфейсы. Сборочные файлы, автоматически созданные папки Unreal, ключи подписи и приватные данные не должны попадать в систему контроля версий.

---

## Official Android SDK references

- [Android API levels](https://developer.android.com/guide/topics/manifest/uses-sdk-element)
- [Set up the Android 17 SDK](https://developer.android.com/about/versions/17/setup-sdk)

## Visual reference credits

- [Unreal Engine 5 car cinematic — Behance](https://www.behance.net/gallery/191834687/Unreal-Engine-5-car-cinematic)
- [Unreal Engine 5.3 car cinematic — Behance](https://www.behance.net/gallery/199895399/Unreal-Engine-53-Car-Cnematic-by-Oscar-Creativo)
- [Car Simulation — Dribbble](https://dribbble.com/shots/20720651-Car-Simulation)

These references are included for visual direction only. They are not owned by this project and are not shipped game assets.
