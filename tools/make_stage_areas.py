"""Writes src/port/game_platform/generated/stage_areas.c from the game code, for the debug menus: each area's spawn list and
doors (found through the area setup functions in g_enterAreaByStage), and the names of the object types each stage
(through g_stageSetups) and the common code have. Run again after copying a decomp commit that renames them:

    python tools/make_stage_areas.py
"""

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SOURCE = ROOT / "src"
OUTPUT = ROOT / "src" / "port" / "game_platform" / "generated" / "stage_areas.c"
TYPE_POINTERS = ["g_actorTypes", "g_modelTypes", "g_objectTypes", "g_unitTypes", "g_smallTypes"]
TWO_LEVELS = {"g_actorTypes", "g_modelTypes"}  # a list of functions by subtype for each type
# The table a stage's setup stores in one of those, whether as the name or through a cast
SET_TO = r"\)?\s*=\s*(?:\(GameAddress\)|\(\w+ \*\))?\s*(?:\(\*\(\w+ \(\*\)\[\]\)&|\(\(\w+ \*\))?(\w+)"


def game_files():
    for path in SOURCE.rglob("*.c"):
        if path.relative_to(SOURCE).parts[0] != "port":
            yield path, path.read_text(encoding="utf-8", errors="replace")


def function_bodies(texts, parameters):
    bodies = {}
    for _, text in texts:
        for match in re.finditer(r"^void (\w+)\(" + parameters + r"\)\s*\{", text, re.M):
            depth, at = 1, match.end()
            while depth and at < len(text):
                depth += {"{": 1, "}": -1}.get(text[at], 0)
                at += 1
            bodies[match.group(1)] = text[match.end():at]
    return bodies


def arrays(texts):
    """Every array the game code defines, with its size and its entries (a name, or None for 0)"""
    found = {}
    for path, text in texts:
        if not path.name.endswith("_data.c"):
            continue
        for match in re.finditer(r"(\w+)\[(\d*)\]\s*=\s*\{(.*?)\};", text, re.S):
            body = re.sub(r"/\*.*?\*/", "", match.group(3), flags=re.S)
            entries = []
            for entry in body.split(","):
                entry = entry.strip()
                if not entry:
                    continue
                names = re.findall(r"[A-Za-z_]\w*", entry)
                entries.append(names[-1] if names else None)
            # A table defined without its size has as many as it lists
            found[match.group(1)] = (int(match.group(2)) if match.group(2) else len(entries), entries)
    return found


def readable(name, prefix=""):
    """What a type is, from its name: g_abandonedMineJumpingHorokkoSubtypes -> Jumping Horokko; empty for a type with
    only a number (ModelType1ASubtypes)"""
    for start in (prefix, "g_"):
        if start and name.startswith(start):
            name = name[len(start):]
            break
    for end in ("Subtypes", "States"):
        if name.endswith(end) and len(name) > len(end):
            name = name[: -len(end)]
    if name.startswith("Update") and len(name) > 6 and name[6].isupper():
        name = name[6:]
    if re.fullmatch(r"(Actor|Model)?Type[0-9A-F]+", name):
        return ""
    name = name.replace("_", " ")
    name = re.sub(r"(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])", " ", name)
    return " ".join(name.split()).replace("Mega Man", "MegaMan")


def subtype_name(type_name, function_name):
    """An actor's or a model's subtype: its type's name, and its function's when that says more (Treasure Chest:
    Mimic)"""
    if not type_name or function_name == type_name:
        return function_name or type_name
    if function_name.startswith(type_name + " "):
        function_name = function_name[len(type_name) + 1:]
    return f"{type_name}: {function_name}" if function_name else type_name


def c_string(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def main():
    texts = list(game_files())
    def table_names(name):
        for _, text in texts:
            match = re.search(name + r"\[(\d+)\]\s*=\s*\{(.*?)\};", text, re.S)
            if match:
                body = re.sub(r"/\*.*?\*/", "", match.group(2), flags=re.S)
                return [entry.strip() for entry in body.split(",") if entry.strip()]
        sys.exit(name + " isn't in the game code")
    entries = table_names("g_enterAreaByStage")
    setups = table_names("g_stageSetups")
    enter_bodies = function_bodies(texts, "int mode")
    setup_bodies = function_bodies(texts, "void")
    defined = arrays(texts)
    lines = [
        "/* Made by tools/make_stage_areas.py from the game code. Don't edit. */",
        '#include "game_platform/generated/stage_areas.h"',
        "",
    ]
    externs, stages, type_lists, written = set(), [], [], {}
    door_scenes = 0

    def type_list(table, two_levels):
        """A table's types, written once: each type, or each subtype for an actor or a model"""
        if not table:
            return "{0, 0}"
        if table not in defined:
            sys.exit(table + " isn't in the game code")
        if table not in written:
            items = defined[table][1]
            prefix = re.sub(r"(Actor|Model|Object|Unit|Small)Types$", "", table)
            rows = []
            for index, item in enumerate(items):
                if not item:
                    continue
                if not two_levels:
                    rows.append((index, 0, readable(item)))
                    continue
                for subtype, function in enumerate(defined.get(item, (0, []))[1]):
                    if function:
                        rows.append((index, subtype, subtype_name(readable(item, prefix), readable(function))))
            rows = [f"{{{index}, {subtype}, {c_string(name)}}}" for index, subtype, name in rows]
            name = f"k_types_{len(written)}"
            type_lists.append(f"static const TypeName {name}[{max(len(rows), 1)}] = {{  /* {table} */")
            type_lists.extend(f"    {row}," for row in rows or ["{0, 0, \"\"}"])
            type_lists.append("};")
            written[table] = f"{{{name}, {len(rows)}}}"
        return written[table]

    for stage, (enter, setup) in enumerate(zip(entries, setups)):
        body = enter_bodies.get(enter, "")
        spawns = re.search(r"(g_\w+AreaEntities)\[", body)
        if not spawns or spawns.group(1) not in defined:
            sys.exit(f"No spawn lists found for stage {stage:02X} ({enter})")
        doors = re.search(r"(g_\w+AreaDoors)\[", body)
        doors = doors.group(1) if doors and doors.group(1) in defined else None  # the first stages have none
        externs.add(spawns.group(1))
        if doors:
            externs.add(doors)
        types = []
        for pointer in TYPE_POINTERS:
            found = re.search(r"\b" + pointer + SET_TO, setup_bodies.get(setup, ""))
            types.append(type_list(found.group(1) if found else None, pointer in TWO_LEVELS))
        scenes = re.search(r"\bg_stageEventScenes" + SET_TO, setup_bodies.get(setup, ""))
        scenes = defined.get(scenes.group(1), (0, []))[1] if scenes else []
        door_scene = int(len(scenes) > 6 and scenes[6] == "RunDoorScene6")
        door_scenes += door_scene
        stages.append(f"    {{{spawns.group(1)}, {defined[spawns.group(1)][0]}, {doors or '0'}, "
                      f"{defined[doors][0] if doors else 0}, {{{', '.join(types)}}}, {door_scene}}},")
    for pointer in TYPE_POINTERS + ["g_stageEventScenes"]:
        if not any(re.search(r"\b" + pointer + SET_TO, body) for body in setup_bodies.values()):
            sys.exit("No stage's setup sets " + pointer)
    common = [type_list(table, False) for table in ("g_effectTypes", "g_commonModelTypes", "g_commonUnitTypes")]
    lines += [f"extern uint8_t *{name}[];" for name in sorted(externs)]
    lines += [""] + type_lists + ["", f"const StageAreas g_stageAreas[{len(stages)}] = {{"] + stages + ["};", ""]
    lines += [f"const TypeList g_commonTypes[3] = {{{', '.join(common)}}};", ""]
    OUTPUT.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print(f"{OUTPUT.relative_to(ROOT)}: {len(stages)} stages, {len(written)} type tables, "
          f"{door_scenes} stages whose event scene 6 is RunDoorScene6")


if __name__ == "__main__":
    main()
