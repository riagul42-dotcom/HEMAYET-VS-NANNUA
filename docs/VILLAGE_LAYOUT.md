# Village Arena Layout — L_FightArena

Coordinates in Unreal units (1 m ≈ 100 uu). Arena center at origin.

```
            N (+Y, camera side)
   Trees / bamboo groves / houses backdrop (-Y)

        ┌─────────────────────────────┐
        │      RICE PADDY FIELDS      │
        │   (green rows + water)      │
        │                             │
   Pond │   ┌───────────────────┐     │ Houses
  +bridge│   │   FIGHT ARENA     │     │
        │   │  dirt circle r≈18m │     │
        │   │  P1 ←—— 10m ———→ P2│     │
        │   └───────────────────┘     │
        │      RICE PADDY FIELDS      │
        └─────────────────────────────┘
```

## Elements (auto-built by `Content/Python/build_village.py`)

| Element | Location | Notes |
|---|---|---|
| Ground plane | origin, 80×80 m | grass green |
| Arena floor | origin | dirt cylinder r=18 m |
| Arena ring | origin | white boundary |
| Paddy rows | x = ±30, 12 rows each | green boxes + water strips |
| Pond | (-38, 5) | blue-ish cylinder |
| Bamboo bridge | x -32→-23 over pond | 7 planks |
| Houses | (-25,-25), (28,-22), (0,-35) | cube + rotated roof + door |
| Bamboo groves | 6 clusters | 4 poles + crossbar each |
| Haystacks | (-15,-15), (18,18) | cones |
| Trees | 4 positions | trunk + foliage sphere |
| Dirt road | through arena | visual only |
| Sun / SkyLight / Fog | — | daytime look |
| PlayerStart P1/P2 | (-10,0) / (10,0) | face each other |

## Manual steps after script runs
1. Open `L_FightArena`, press **Build** (lighting) — or add a SkyLight capture + Lumen is on by default.
2. Add `PostProcessVolume` (unbound, infinite extent) for color grading.
3. Spectator villagers: spawn ~10 `BP_Villager` (capsule + static mesh) around arena edge — Phase 2.
4. Animals: cow/goat/duck/chicken static meshes scattered — Phase 2.
5. Replace placeholder shapes with real meshes/materials (colors via material instances).
