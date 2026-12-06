import unreal
import csv

from ue_utils import validate_header, build_effect_paths_from_row

CSV_PATH = r"E:\Unreal\Projicts\LOLDemo\Content\Python\items.csv"
CATALOG_PATH = "/Game/Blueprint/Data/DA_ItemData"

def main():
    unreal.log("[Import] start")

    if not unreal.Paths.file_exists(CSV_PATH):
        unreal.log_error("[Import] CSV not found: " + CSV_PATH)
        return

    with open(CSV_PATH, "r", encoding="utf-8-sig") as f:
        reader = csv.DictReader(f)
        rows = list(reader)
        fieldnames = reader.fieldnames

    # ★ 新增：校验表头
    missing = validate_header(reader.fieldnames)
    if missing:
        unreal.log_error("[Import] CSV 缺少列: " + ", ".join(missing))
        return

    unreal.log("[Import] rows = " + str(len(rows)))

    catalog = unreal.load_asset(CATALOG_PATH)
    if not catalog:
        unreal.log_error("[Import] asset not found: " + CATALOG_PATH)
        return

    new_items = []
    for row in rows:
        item = unreal.DemoItemData()
        item.set_editor_property("ItemId", row["ItemId"])
        item.set_editor_property("DisplayName", unreal.Text(row["DisplayName"]))
        item.set_editor_property("Price", int(row["Price"]))
        item.set_editor_property("Description", unreal.Text(row.get("Description", "")))

        icon_path = row.get("Icon", "").strip()
        if icon_path:
            item.set_editor_property("Icon", unreal.load_asset(icon_path))

        effects = []
        for path in build_effect_paths_from_row(row):
            asset = unreal.load_asset(path)
            if asset:
                effects.append(asset.generated_class())
            else:
                unreal.log_warning("[Import] failed: " + path)
        item.set_editor_property("StatEffects", effects)

        new_items.append(item)

    catalog.set_editor_property("ItemsData", new_items)
    unreal.EditorAssetLibrary.save_loaded_asset(catalog)
    unreal.log("[Import] done, count = " + str(len(new_items)))

main()