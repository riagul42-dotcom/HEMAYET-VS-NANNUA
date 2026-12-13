# Roadmap

## Phase 0 — Setup (in progress)
- [x] GitHub repo created: HEMAYET-VS-NANNUA
- [x] Project scaffold: .uproject, Config INIs, C++ game classes
- [ ] Install Epic Games Launcher (winget)
- [ ] Install UE 5 + Android SDK/NDK via launcher
- [ ] Visual Studio 2022 with "Game development with C++" workload (needed to compile C++)

## Phase 1 — Playable core (first version target)
- [ ] Generate project from .uproject in UE editor
- [ ] Build L_FightArena: flat paddy field, dirt arena circle, simple lighting
- [ ] Create BP_Hemayet / BP_Nannua child classes of HVNFighterCharacter with distinct meshes
- [ ] Set up two PlayerControllers (local multiplayer split) with touch widgets
- [ ] Verify: punch/kick/block/jump, health bars, 2-min timer, best-of-3, winner banner

## Phase 2 — Village map & presentation
- [ ] Expand arena: pond, bamboo bridge, houses, trees, haystacks, market stalls
- [ ] Animals (cow, goat, ducks, chickens) as ambient actors
- [ ] Spectator villagers with idle/clap animations
- [ ] Day/night cycle + rain particle system

## Phase 3 — Content & polish
- [ ] Character models in Blender → FBX → import with skeleton & animations
- [ ] Bengali font (Noto Sans Bengali) for HUD/dialogue
- [ ] Bengali voice lines (recorded or TTS)
- [ ] Sound effects: hits, footsteps in mud, crowd, ambient village
- [ ] Winner dance, mud-slip reaction, combos
- [ ] Main menu flow (all 8 menu items)

## Phase 4 — Android release
- [ ] Android SDK/NDK/JDK setup in UE project settings
- [ ] Landscape orientation lock, touch UI scaling for phones/tablets
- [ ] Performance pass: LODs, texture streaming, mobile shaders
- [ ] Build APK → AAB, test on physical device
- [ ] Play Store listing assets (icon, screenshots, Bengali description)

## Known gaps / TODOs in code
- Dialogue text isn't displayed on HUD yet (PlayDialogue only logs) — wire to a subtitle widget
- Round reset (ResetRound) needs implementation: restore health, reset positions
- GetOpponent() only finds player-controlled pawns — extend to find all fighters for practice/AI modes
- AI opponent for PRACTICE MODE and TOURNAMENT not yet implemented
- Camera: needs a dedicated battle camera actor that frames both fighters (default char camera won't cut it)
