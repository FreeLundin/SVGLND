import unreal
import re

# Utility script for fixing invalid BlendSpace samples and
# scanning logs for missing dependent packages.
#
# Usage:
#   - Load this file in the Unreal Editor's Python console:
#         exec(open(r"<path>\clean_blendspaces.py").read())
#   - Call clean_blendspaces() to automatically remove any
#     samples that reference None or invalid animations.
#   - Call parse_log_for_missing(log_path) to print a list of
#     missing package names from an editor log file.
#   - Optionally call find_references(pkg_list) to show
#     assets that still reference those missing packages.


def clean_blendspaces():
    """Scan all BlendSpace/BlendSpace1D assets and remove samples
    whose animation property is missing or invalid.  Saves any asset
    that is modified and prints a summary."""

    registry = unreal.AssetRegistryHelpers.get_asset_registry()
    filter = unreal.ARFilter(
        class_names=["BlendSpace", "BlendSpace1D"],
        recursive_paths=True
    )
    assets = registry.get_assets(filter)

    changed = 0
    for asset_data in assets:
        bs = unreal.load_asset(asset_data.object_path)
        if not bs:
            continue
        # sample_data is an array of BlendSampleData
        original = list(bs.sample_data)
        cleaned = []
        for sample in original:
            anim = sample.animation
            if anim is None:
                continue
            # sometimes the asset exists but is pending/invalid
            if isinstance(anim, unreal.SoftObjectPath):
                # try loading and skip if None
                loaded = unreal.EditorAssetLibrary.load_asset(str(anim))
                if not loaded:
                    continue
            cleaned.append(sample)
        if len(cleaned) != len(original):
            bs.sample_data = cleaned
            if unreal.EditorAssetLibrary.save_loaded_asset(bs):
                removed = len(original) - len(cleaned)
                unreal.log_warning(
                    f"Removed {removed} invalid samples from {bs.get_path_name()}"
                )
                changed += 1
            else:
                unreal.log_error(f"Failed to save asset {bs.get_path_name()}")
    unreal.log(f"BlendSpace cleanup complete, {changed} assets modified.")


def parse_log_for_missing(log_path: str):
    """Read an Unreal editor log and report unique missing packages."""

    pattern = re.compile(r"dependent package ([^ ]+) was not available")
    missing = set()

    try:
        with open(log_path, "r", encoding="utf-8", errors="ignore") as f:
            for line in f:
                m = pattern.search(line)
                if m:
                    missing.add(m.group(1))
    except Exception as e:
        unreal.log_error(f"Could not open log file: {e}")
        return

    if not missing:
        unreal.log("No missing packages found in log.")
        return

    unreal.log("Missing packages detected:")
    for pkg in sorted(missing):
        unreal.log(pkg)
    return missing


def find_references(package_names):
    """Given an iterable of package names, list assets that reference them."""
    for pkg in package_names:
        refs = unreal.EditorAssetLibrary.find_package_referencers_for_asset(pkg, True)
        unreal.log(f"References to {pkg} ({len(refs)}): {refs}")


if __name__ == "__main__":
    # Example invocation when running directly; adjust path as needed.
    unreal.log("clean_blendspaces.py loaded - call clean_blendspaces() to run")
