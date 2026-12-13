# HEMAYET VS NANNUA — Create character Blueprint children
# Run inside Unreal Editor Python console AFTER the C++ module is compiled.
# Creates /Game/Blueprints/BP_Hemayet and BP_Nannua deriving from HVNFighterCharacter.

import unreal

PKG = "/Game/Blueprints"
PARENT_PATH = "/Script/HemayetVsNannua.HVNFighterCharacter"

def get_parent_class():
    # Native class reflected into Python
    cls = getattr(unreal, "HVNFighterCharacter", None)
    if cls is None:
        cls = unreal.load_class(None, PARENT_PATH)
    return cls

def ensure_package(path):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)

def set_cdo_prop(bp, name, value):
    gen = bp.generated_class()
    cdo = unreal.get_default_object(gen)
    cdo.set_editor_property(name, value)

def create_fighter_bp(name, is_p1, display_name):
    asset_path = f"{PKG}/BP_{name}"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log(f"{asset_path} already exists, skipping")
        return unreal.load_asset(asset_path)

    parent = get_parent_class()
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent)
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    bp = tools.create_asset(f"BP_{name}", PKG, unreal.Blueprint, factory)
    set_cdo_prop(bp, "bIsPlayerOne", is_p1)
    set_cdo_prop(bp, "FighterName", unreal.Name(display_name))
    unreal.EditorAssetLibrary.save_loaded_asset(bp)
    unreal.log(f"Created {asset_path}")
    return bp

def main():
    ensure_package(PKG)
    create_fighter_bp("Hemayet", True, "Hemayet")
    create_fighter_bp("Nannua", False, "Nannua")
    unreal.log("Done. Assign skeletal meshes + animations in each BP, then set DefaultPawnClass or place pawns in the level.")

main()
