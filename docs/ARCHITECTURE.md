# Architecture — v0.1

## Runtime flow
ScriptHookV calls the plugin entry point. The entry point registers one game-thread callback. The callback advances the runtime; the runtime updates configuration, input sampling, and enabled modules in a fixed order.

## Module boundaries
- Core owns lifecycle and update scheduling only.
- GameAPI is the sole boundary for game natives, player/entity handles, raycasts and input.
- Feature modules consume GameAPI and configuration; they do not call platform APIs directly.
- Config owns defaults, parsing, validation and persistence.
- UI and audio receive events from gameplay modules rather than owning gameplay state.

## Planned flight state machine
Grounded → Takeoff → Hover → Boost → Superboost → Braking → Landing → Grounded.
Transitions must be explicit, input-driven, and interrupted safely if the player dies, enters a vehicle, or the game loses control.

## Planned combat pipeline
Input → camera/aim raycast → target validation → damage application → optional physical response → optional visual/audio feedback.
Visual effects and sound are independent from damage so they can be disabled without disabling gameplay damage.

## Safety and quality gates
- No per-frame allocations in hot paths where avoidable.
- Validate entity handles before use.
- Clamp configuration values.
- Avoid blocking waits and long loops on the game thread.
- Add a compile check and focused tests for pure logic at each milestone.
