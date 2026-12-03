# Game Design

## Core concept

A single-player, offline 3D driving/racing game. The player drives against AI opponents on authored routes. The experience should feel grounded and believable rather than arcade-like, while remaining accessible on touchscreens.

## Core loop

1. Select a vehicle and route.
2. Start an offline race.
3. Drive against AI opponents.
4. Finish the event and receive a result.
5. Unlock or select additional content as the project grows.

## Driving feel

- Predictable steering with configurable sensitivity.
- Acceleration, braking, traction, and suspension tuned for mobile play.
- Camera follow with smoothing and adjustable distance.
- Optional assists for steering and braking.
- No requirement for a full simulation-grade tire model in the first prototype.

## AI opponents

- Start with route waypoints and lane targets.
- Use look-ahead steering and speed targets.
- Add simple obstacle awareness and passing behavior after basic navigation works.
- Stagger expensive decisions; avoid running full AI logic every frame.
- Keep all race logic local so gameplay works without a network connection.

## Mobile controls

- On-screen steering, throttle, and brake.
- Configurable button size and placement.
- Optional tilt steering can be considered later, but should not be required.
- Pause menu and graphics settings must be reachable on small screens.

## Visual identity

Aim for realistic proportions, materials, and lighting:
- PBR vehicle paint, glass, rubber, metal, and road materials.
- Believable road markings and environment scale.
- Natural daylight as the first lighting target.
- Restrained camera effects; avoid effects that reduce visibility or cost too much GPU time.

Do not use copyrighted game assets, branding, maps, or copied UI from other games.
