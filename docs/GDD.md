# GDD — HEMAYET VS NANNUA: ধানখেতের লড়াই

Full design specification (translated summary of the original Bengali document).

## 1. Overview
- **Title**: HEMAYET VS NANNUA (হেমায়েত বনাম নান্নুয়া)
- **Genre**: 3D Fighting Game
- **Platform**: Android, landscape, Unreal Engine 5, realistic 3D
- **Players**: 2 on the same device, split-screen touch controls
- **Language**: Bengali

## 2. Characters
- **Hemayet (P1)**: distinct look/outfit; walk, run, punch, kick, jump, block, special, Bengali voice/dialogue.
- **Nannua (P2)**: different appearance, outfit, hair; same moveset.

Intro lines:
- Hemayet: "এই নান্নুয়া, আয় মাঠে!" / "এবার কিন্তু ছাড় নাই!" / "দেখি কত শক্তি আছে!"
- Nannua: "আগে ধরতে পারলে ধর!" / "এত সহজে হারব না!" / "আজ তোকে হারাব!"
- End: "হেমায়েত বিজয়ী!" / "নান্নুয়া বিজয়ী!"

## 3. Environment — Bangladeshi village
Rice paddy fields, dirt roads, pond, bamboo bridge, village houses, cows/goats, ducks/chickens, bamboo groves, haystacks, village market, farmer's house, rice-drying yard.

## 4. Combat
Punch, kick, quick attack, heavy attack, block, jump, run, dash, special combo, knockdown & get-up. All fictional and entertainment-only.

## 5. Controls
Each player: movement joystick + Punch / Kick / Jump / Block / Special buttons. Simultaneous multi-touch on one screen.

## 6. Camera
Third-person 3D, frames both fighters, zooms with distance, landscape.

## 7. Rules
Health 100, 2-minute rounds, best-of-3 rounds (first to 2), scoreboard, winner announcement.

## 8. Main menu
PLAY GAME / TWO PLAYER / CHARACTER SELECT / PRACTICE MODE / TOURNAMENT / SETTINGS / SOUND SETTINGS / EXIT GAME

## 9. Extra features
Run in paddy, slip in mud, villager spectators with cheering/applause, winner dance, day & night, rain/weather, outfits, more villages/arenas, Bengali sound effects.

## 10. Toolchain
Epic Games Launcher, UE5, Blender, Android Studio, Git, GitHub, Visual Studio (C++).

## 11. Git / GitHub
Repo: `HEMAYET-VS-NANNUA` — "A 3D Bangladeshi Village Fighting Game Developed with Unreal Engine 5."
- Git LFS for binary assets (.uasset, .umap, textures, audio, FBX)
- Do NOT commit Intermediate/, Saved/, DerivedDataCache/ (see .gitignore)
- Commit & push after every meaningful change

## 12. Android release
Android SDK setup, landscape, touch controls, graphics optimization, APK/AAB build, on-device testing, Play Store readiness.

## 13. Milestones (14 steps from spec)
1. Install UE5
2. Third-person Blueprint project
3. Paddy field map
4. Hemayet & Nannua characters
5. Two-player controls
6. Combat system
7. Health & score
8. Bengali dialogue
9. Same-device 2-player test
10. Android APK
11. GitHub backup
12. Test & release

**First version priority**: one small paddy arena, both characters, controls, fighting, health, winner announcement — then expand.
