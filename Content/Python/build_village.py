# HEMAYET VS NANNUA — Auto-build the village fight arena
# Run inside Unreal Editor: Tools > Python > build_village.py
# Requires UE 5.x Python plugin (enabled by default).

import unreal

LEVEL_PATH = "/Game/Maps/L_FightArena"

def get_subsystem(cls):
    return unreal.get_editor_subsystem(cls)

editor_level = get_subsystem(unreal.LevelEditorSubsystem)
editor_actors = get_subsystem(unreal.EditorActorSubsystem)
asset_tools = get_subsystem(unreal.EditorAssetLibrary)

def clear_and_new_level():
    editor_level.new_level(LEVEL_PATH)

def load_mesh(path):
    return unreal.load_asset(path)

CUBE = "/Engine/BasicShapes/Cube"
SPHERE = "/Engine/BasicShapes/Sphere"
CYLINDER = "/Engine/BasicShapes/Cylinder"
CONE = "/Engine/BasicShapes/Cone"
PLANE = "/Engine/BasicShapes/Plane"

def spawn_static(name, mesh_path, location, scale=(1,1,1), rotation=(0,0,0)):
    mesh = load_mesh(mesh_path)
    actor = editor_actors.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*location))
    actor.set_actor_label(name)
    actor.set_actor_rotation(unreal.Rotator(*rotation), False)
    smc = actor.static_mesh_component
    smc.set_static_mesh(mesh)
    smc.set_mobility(unreal.ComponentMobility.MOVABLE)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

def spawn_player_start(name, location, yaw=0):
    actor = editor_actors.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(*location))
    actor.set_actor_label(name)
    actor.set_actor_rotation(unreal.Rotator(0, yaw, 0), False)
    return actor

def build():
    clear_and_new_level()

    # ---------- Ground: big grass plane ----------
    spawn_static("Ground", PLANE, (0, 0, 0), scale=(40, 40, 1), )

    # ---------- Fight arena: packed dirt circle (flattened cylinder) ----------
    spawn_static("ArenaFloor", CYLINDER, (0, 0, 2), scale=(18, 18, 0.2))
    # white boundary ring
    spawn_static("ArenaRing", CYLINDER, (0, 0, 4), scale=(18.5, 18.5, 0.05))

    # ---------- Rice paddy rows (surrounding field) ----------
    # thin green boxes in rows on both sides of arena
    for side in (-1, 1):
        for i in range(12):
            y = -30 + i * 5.5
            spawn_static(f"Paddy_{side}_{i}", CUBE,
                         (side * 30, y, 1), scale=(10, 2.5, 0.4))
            # water strip between rows
            spawn_static(f"PaddyWater_{side}_{i}", CUBE,
                         (side * 30, y + 2.7, 0.6), scale=(10, 0.8, 0.15))

    # ---------- Pond (left side) ----------
    spawn_static("Pond", CYLINDER, (-38, 5, 0.5), scale=(8, 6, 0.1))

    # ---------- Bamboo bridge over pond edge ----------
    for i in range(7):
        spawn_static(f"BridgePlank_{i}", CUBE,
                     (-32 + i * 1.4, 5, 6), scale=(1.2, 3.5, 0.15))

    # ---------- Village houses (backdrop) ----------
    def house(name, loc, rot_y=0):
        spawn_static(name + "_Base", CUBE, loc, scale=(6, 5, 4), rotation=(0, rot_y, 0))
        spawn_static(name + "_Roof", CUBE, (loc[0], loc[1], loc[2] + 3.2),
                     scale=(6.8, 5.8, 0.3), rotation=(0, rot_y + 45, 0))
        spawn_static(name + "_Door", CUBE, (loc[0], loc[1] - 2.6, loc[2] - 0.5),
                     scale=(1.2, 0.2, 2.5), rotation=(0, rot_y, 0))

    house("House1", (-25, -25, 2), 15)
    house("House2", (28, -22, 2), -10)
    house("House3", (0, -35, 2), 0)

    # ---------- Bamboo groves ----------
    for i, (x, y) in enumerate([(-45,-10),(45,12),(-15,32),(20,35),(-48,20),(48,-18)]):
        for j in range(4):
            spawn_static(f"Bamboo_{i}_{j}", CYLINDER,
                         (x + j*0.8, y, 6), scale=(0.25, 0.25, 12))
        spawn_static(f"BambooTop_{i}", CUBE, (x+1.2, y, 11.5), scale=(2.5, 0.4, 0.4))

    # ---------- Haystacks ----------
    spawn_static("Haystack1", CONE, (-15, -15, 3), scale=(3, 3, 4))
    spawn_static("Haystack2", CONE, (18, 18, 3), scale=(2.5, 2.5, 3.5))

    # ---------- Trees ----------
    def tree(name, loc):
        spawn_static(name + "_Trunk", CYLINDER, loc, scale=(0.5, 0.5, 5))
        spawn_static(name + "_Leaf", SPHERE, (loc[0], loc[1], loc[2] + 6), scale=(4, 4, 3.5))
    tree("Tree1", (-30, 15, 0))
    tree("Tree2", (30, -15, 0))
    tree("Tree3", (12, 28, 0))
    tree("Tree4", (-18, -28, 0))

    # ---------- Dirt road through arena ----------
    spawn_static("DirtRoad", CUBE, (0, 0, 3.5), scale=(36, 4, 0.1))

    # ---------- Lighting ----------
    # Directional light (sun)
    sun = editor_actors.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(0, 0, 50))
    sun.set_actor_label("Sun")
    sun.set_actor_rotation(unreal.Rotator(-45, -30, 0), False)
    sun_component = sun.get_component_by_class(unreal.DirectionalLightComponent)
    sun_component.set_editor_property("intensity", 5.0)
    sun_component.set_editor_property("light_color", unreal.Color(255, 244, 214, 255))

    # Sky light
    sky = editor_actors.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 30))
    sky.set_actor_label("SkyLight")
    sky_component = sky.get_component_by_class(unreal.SkyLightComponent)
    sky_component.set_editor_property("real_time_capture", True)

    # Fog for atmosphere
    fog = editor_actors.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(0, 0, 10))
    fog.set_actor_label("Fog")
    fog_component = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fog_component.set_editor_property("fog_density", 0.02)

    # ---------- Player starts ----------
    spawn_player_start("P1_Start", (-10, 0, 5), 0)
    spawn_player_start("P2_Start", (10, 0, 5), 180)

    # ---------- Battle camera (frames both fighters, auto-zoom) ----------
    cam_cls = getattr(unreal, "HVNBattleCamera", None) or unreal.load_class(None, "/Script/HemayetVsNannua.HVNBattleCamera")
    if cam_cls:
        cam = editor_actors.spawn_actor_from_class(cam_cls, unreal.Vector(0, 30, 10))
        cam.set_actor_label("BattleCamera")

    # ---------- Save ----------
    unreal.EditorLoadingAndSavingUtils.save_current_level()
    unreal.log("L_FightArena built: village paddy arena with pond, bridge, houses, bamboo, trees, haystacks.")

if __name__ == "__main__":
    build()
else:
    # allow exec(open(...).read()) style
    pass
