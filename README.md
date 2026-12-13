# HEMAYET VS NANNUA — ধানখেতের লড়াই

A 3D Bangladeshi village fighting game built with **Unreal Engine 5**, targeting **Android** (landscape, two players on one device).

- **GitHub**: https://github.com/riagul42-dotcom/HEMAYET-VS-NANNUA
- **Engine**: Unreal Engine 5 (C++ + Blueprints)
- **Language**: Bengali UI and dialogue

## Characters

| | Player 1 | Player 2 |
|---|---|---|
| Name | হেমায়েত (Hemayet) | নান্নুয়া (Nannua) |
| Side | Left half of screen | Right half of screen |

## Controls

**Hemayet (P1)** — keyboard: WASD move, Space jump, Left-click punch, Right-click kick, Shift block, E special.
**Nannua (P2)** — keyboard: Arrow keys move, Enter jump, A punch, S kick, D block, F special.

On Android, each player gets a virtual joystick + Punch / Kick / Jump / Block / Special buttons on their half of the screen.

## Game rules

- Health 100 per fighter, 2-minute rounds, first to win 2 rounds takes the match.
- Block reduces damage to 20%. Special attacks can knock down.
- Match ends with a victory announcement and winner dance.

## Project layout

```
Config/            Engine, game, and input settings
Source/HemayetVsNannua/
  HVNFighterCharacter  Fighter pawn: movement, combat states, health, hit detection
  HVNPlayerController  Per-player input + touch widget spawning
  HVNGameMode          Match timer, rounds, win detection
  HVNFightHUD          Health bars, timer, Bengali labels
  HVNTouchControls     Split-screen touch UI (P1 left / P2 right)
  HVNFighterTypes      Shared enums
```

## Roadmap

1. Install UE 5 + Android toolchain (Epic Games Launcher)
2. Create `L_FightArena` map: rice field, pond, bamboo bridge, village houses
3. Model Hemayet & Nannua (Blender), add animations (idle/walk/punch/kick/jump/block/hit/down/dance)
4. Wire touch widgets in UMG, add Bengali font (e.g. Noto Sans Bengali)
5. Menu flow: PLAY GAME / TWO PLAYER / CHARACTER SELECT / PRACTICE / TOURNAMENT / SETTINGS / EXIT
6. Polish: crowd spectators, animals, day/night, rain, win dance
7. Package Android APK/AAB and test on device

See `docs/GDD.md` for the full design document (Bengali spec) and `docs/ROADMAP.md` for milestones.
