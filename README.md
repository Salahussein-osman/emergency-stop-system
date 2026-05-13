# Industrial Emergency Stop System

**Arduino project** — Fail-safe emergency stop with relay cutoff.

## Features
- <100ms response time (verified with motor load)
- Normally-closed E-stop button (failsafe)
- Power loss = safe state (relay de-energizes)
- Manual reset required after E-stop
- 5s cooldown period

## Code
`emergency_stop.ino` — state machine (Safe → Running → E-Stop), relay control, LED blink indicator.

## Skills
Fail-Safe Design · Real-Time Control · Relay Logic · Safety Standards
