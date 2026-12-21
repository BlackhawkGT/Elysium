"""Writes src/port/game_platform/generated/story_visits.c from the game code, for the story tour (Elysium --story-tour):
the visits that show each area in each of its story states, and how to make a chapter that no save holds from the
one before it. Run again after copying a decomp commit:

    python tools/make_story_visits.py

An area's story states come from what decides its loading: the stage's file choice, its setup, the area's entry,
the area's update for each story value (the stages' [story][area] tables) and the first state of each entity the
area spawns. Each different update, and each side of a story value those compare against, is one visit. It is made at
the first story value it covers, where the story first plays it, unless it covers the game's start or its update does
nothing of the story's; then at the latest. Flags the area needs from another area are in PAIRINGS, read from the
code."""

import pathlib
import re
import sys
from collections import defaultdict

ROOT = pathlib.Path(__file__).resolve().parent.parent
SOURCE = ROOT / "src"
OUTPUT = ROOT / "src" / "port" / "game_platform" / "generated" / "story_visits.c"

# Where each chapter's story value goes up, in the order the story plays them. "event" counts the whole event the
# call is in, "update" the area update and the events it starts, "world map" the departure rule alone.
ADVANCES = [
    ("event", "AbandonedMineEvent54_LockDoorsAndFinish"),       # 0 to 1
    ("event", "Stage52Event_RestoreRandomSeedAndFinish"),                # the Sulphur Bottom deck's event 5B leads there
    ("world map", "Stage01Event_PickPoktePlains"),            # leaving with location set 2
    ("event", "MandaEvent1C_ChangeAreaAndResetMapPieces"),               # after the Jagd Krabbe at Pokte Village
    ("event", "SulphurBottomEvent65_ChangeAreaAndFinish"),       # the first key
    ("update", "UpdateStage46Area0"),              # Stage01EventStep7 sends location set 5 to stage 46
    ("update", "UpdateNinoRoofArea0_Story6"),
    ("world map", "Stage01Event_PickCalbania"),            # location set 7, which story 7 picks once flag 0x582 is set
    ("update", "UpdateGlydesBaseB_Area1"),
    ("update", "UpdateNinoRoofArea1"),
    ("event", "SulphurBottomEvent66_ClearSecondKeyAndFinish"),       # the second key
    ("world map", "Stage01Event_PickSaulKadaOrKimotoma"),            # location set 11
    ("update", "UpdateKimotomaF_RuinGate_Story12"),
    ("event", "SulphurBottomEvent67_ChangeAreaAndFinish"),       # the third key
    ("world map", "Stage01Event_PickYosyonke"),            # location set 14
    ("event", "Stage53Event62_ChangeStageAndFinish"),
    ("event", "Stage1CEvent_ChangeStageAndFinish"),                # Forbidden Island's event 29 leads there
    ("event", "CalbaniaEvent69_FadeOutAndChangeStage"),
]

# Flags an area's story state needs from another area: (stage, areas, story, flags, where the code sets them). Each
# makes a visit of the areas listed, or of every area of the stage for None, in that story value with those flags set.
PAIRINGS = [
    (0x0E, None, 15, [0x5A0], "UpdateStage53Area0 sets 0x5A0 and starts event 60, which ends in area 2, and "
                              "ChooseCalincaTundraBFiles then picks files 0x60 and 0x61, the Gemeinschaft's"),
    (0x0E, None, 15, [0x5A0, 0x581, 0x5A1], "UpdateStage53Area1 sets 0x5A1 and starts event 61, which goes to area "
                                            "2, after UpdateCalincaTundraB_Area2 set 0x581 at the fight's start, and "
                                            "the files are 0x62 and 0x63"),
    (0x53, None, 15, [0x5A0, 0x581], "after event 60 and the fight's start, when ChooseFilesByStoryFlags picks 0x137 "
                                     "and 0x138"),
    (0x53, None, 15, [0x5A0, 0x581, 0x5A1, 0x585], "after event 61 and the late train in Calinca Tundra B, when "
                                                   "ChooseFilesByStoryFlags picks 0x139 and 0x13A"),
    (0x13, None, 4, [0x5B0, 0x5B1], "BolaShared_DefeatAndVanish sets 0x5B1 when Bola is beaten, after "
                                    "UpdateMandaRuinsB_Area1_Story4 set 0x5B0 with his entrance, and "
                                    "ChooseMandaRuinsBFiles then picks 0x74"),
    (0x19, None, 6, [0x580, 0x581], "Ruminoa B's text sets 0x580 and 0x581, and ChooseDefensePlatformCFiles then "
                                    "picks 0x97 and 0x98"),
    (0x1F, None, 8, [0x586], "CalbaniaBaseFrontSpawner_Variant3 sets 0x586, and ChooseCalbaniaBaseFrontFiles then "
                             "picks 0xAD and 0xAE"),
    (0x1F, None, 9, [0x590], "UpdateKitoVillageArea0_Story9 sets 0x590, which SetupCalbaniaBaseFront tests"),
    (0x27, [8], 13, [0x044, 0x045], "the text of Saul Kada Ruins B and E (ST27, ST34) sets 0x44 and 0x45 before the "
                                    "boss's room, and ChooseSaulKadaRuinsBFiles then picks 0xC6"),
    (0x42, [14], 18, [0x3E1], "the chest in Defense Area B's area 15 gives the Giant Refractor, which "
                              "UpdateDefenseAreaB_Area14 needs to send out the room's guards"),
]
# Plain visits left out, by stage, story value and area (None for every area). Calinca Tundra B in story 15 without
# 0x5A0 would spawn the Gemeinschaft (UpdateCalincaTundraB_Area2) with files that don't hold it, and the boss's
# entrance in Saul Kada Ruins B (event 40) needs the files of 0x44 and 0x45. Stage 53's areas 1 and 2 come only after
# event 60 set 0x5A0. Pokte Village's area 6 in story 3 (the Jagd Krabbe) comes only at the end of event 1B, which
# area 5's visit plays; loaded on its own, the boss would take an actor no model has used yet, which never happens in
# the story.
PAIRED_ONLY = {(0x0E, 15, None), (0x25, 3, 6), (0x27, 13, 8), (0x53, 15, 1), (0x53, 15, 2)}

# Updates that do nothing of the story's
NOTHING = re.compile(r"DoNothing|UpdateAreaDefault|UnlockAllDoors|UnlockDoor|KeepDoorsUnlocked")
POINTERS = ["g_actorTypes", "g_modelTypes", "g_objectTypes", "g_unitTypes", "g_smallTypes", "g_stageSpawnTriggers",
            "g_stageSpawnGroups"]
DISPATCH = {"g_eventScenes", "g_stageUpdaters", "g_enterAreaByStage", "g_stageSetups", "g_stageFileChoosers"}


def names():
    """Every number the headers name, as #define or in an enum"""
    found = {}
    for path in (ROOT / "include").rglob("*.h"):
        text = re.sub(r"/\*.*?\*/", " ", re.sub(r"\\\n", " ", path.read_text(encoding="utf-8", errors="replace")),
                      flags=re.S)
        for m in re.finditer(r"^#define\s+(\w+)\s+\(?\s*(0x[0-9A-Fa-f]+|\d+)\s*\)?\s*$", text, re.M):
            found[m.group(1)] = int(m.group(2), 0)
        for m in re.finditer(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*,", text, re.M):
            found.setdefault(m.group(1), int(m.group(2), 0))
    return found


NAMES = names()


def value(text):
    """A constant expression's value, or None"""
    def one(m):
        word = m.group(0)
        if re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", word):
            return str(int(word, 0))
        if word in NAMES:
            return str(NAMES[word])
        raise ValueError
    text = re.sub(r"\(\s*(?:unsigned|int|uint32_t|uint16_t|unsigned int)\s*\)", "", text.strip())
    text = re.sub(r"\b(0x[0-9A-Fa-f]+|\d+)[uU]\b", r"\1", text)
    try:
        text = re.sub(r"0x[0-9A-Fa-f]+|\b\d+\b|[A-Za-z_]\w*", one, text)
    except ValueError:
        return None
    if not re.fullmatch(r"[\d\s+\-*()<>|&]+", text):
        return None
    try:
        return int(eval(text))
    except (SyntaxError, ZeroDivisionError):
        return None


def parse():
    """The game code's functions and initialized data, by name, with comments taken out"""
    functions, data = {}, {}
    for path in SOURCE.rglob("*.c"):
        if path.relative_to(SOURCE).parts[0] == "port":
            continue
        rel = path.relative_to(SOURCE).as_posix()
        text = re.sub(r"/\*.*?\*/", " ", path.read_text(encoding="utf-8", errors="replace"), flags=re.S)
        text = re.sub(r"//[^\n]*", " ", text)
        depth, last, start, i = 0, 0, 0, 0
        while i < len(text):
            c = text[i]
            if c in "\"'":
                j = i + 1
                while j < len(text) and text[j] != c:
                    j += 2 if text[j] == "\\" else 1
                i = j + 1
                continue
            if c == ";" and depth == 0:
                last = i + 1
            elif c == "{":
                if depth == 0:
                    start = i
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    header = re.sub(r"^\s*#[^\n]*$", "", text[last:start], flags=re.M).strip()
                    body = text[start:i + 1]
                    if "=" in header:
                        m = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:\)\s*\([^)]*\)\s*)?=\s*$", header)
                        if m:
                            data[m.group(1)] = body
                    else:
                        m = re.search(r"\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*$", header)
                        if m and not re.search(r"\b(struct|union|enum)\b", header.split("(")[0]):
                            functions[m.group(1)] = (rel, body)
                    last = i + 1
            i += 1
    return functions, data


FUNCTIONS, DATA = parse()
LOOKED_FOR = DISPATCH | set(POINTERS) | {
    "g_commonModelTypes", "g_commonUnitTypes", "SetGameFlag", "SetGameFlagAndAppendToLog", "ClearGameFlag",
    "IsGameFlagSet", "StartEventScene", "SetupEventScene", "PlayStageEventScene", "IncrementSceneCommandCounter",
    "storyProgress"} | {function for _, function in ADVANCES}
GONE = LOOKED_FOR - set(DATA) - set(FUNCTIONS) - {
    word for _, body in FUNCTIONS.values() for word in re.findall(r"[A-Za-z_]\w*", body)}
if GONE:
    sys.exit("The game code no longer has " + ", ".join(sorted(GONE)))


def entries(name):
    """The top-level entries of an initializer"""
    body = DATA.get(name, "").strip()[1:-1]
    found, depth, item = [], 0, ""
    for c in body:
        depth += {"{": 1, "(": 1, "}": -1, ")": -1}.get(c, 0)
        if c == "," and depth == 0:
            found.append(item.strip())
            item = ""
        else:
            item += c
    if item.strip():
        found.append(item.strip())
    return found


def table(name):
    """An initializer's entries as the last name in each, None for 0"""
    found = []
    for item in entries(name):
        words = [w for w in re.findall(r"[A-Za-z_]\w*", item) if w not in ("void", "GameAddress")]
        found.append(words[-1] if words else None)
    return found


def arguments(body, function):
    """The text of each call's arguments"""
    found = []
    for m in re.finditer(r"\b" + function + r"\s*\(", body):
        depth, j = 0, m.end() - 1
        while j < len(body):
            depth += {"(": 1, ")": -1}.get(body[j], 0)
            if depth == 0:
                break
            j += 1
        found.append(body[m.end():j])
    return found


def flags(function, call):
    """The constant flags a function passes to call"""
    return {v for v in (value(a) for a in arguments(FUNCTIONS[function][1], call)) if v is not None}


def references(function):
    return set(re.findall(r"\b[A-Za-z_]\w*\b", FUNCTIONS[function][1])) - {function}


def spawn_rows(name):
    """(pool, type, subtype) of each row of a spawn list"""
    rows = []
    for item in entries(name) or ([DATA[name]] if name in DATA else []):
        if not item.startswith("{"):
            continue
        fields = [f.strip() for f in re.split(r",(?![^{]*})", item.strip()[1:-1])]
        if not fields or fields[0] in ("LIST_END", "SPAWN_LIST_END") or value(fields[0]) == 0xFF or len(fields) < 6:
            break
        rows.append((value(fields[2]), value(fields[4]), value(fields[5])))
    return rows


def setup_tables(setup):
    """The tables a stage's setup puts in each of POINTERS"""
    found = defaultdict(set)
    for function in [setup] + [r for r in references(setup) if r in FUNCTIONS and r.startswith("Setup")]:
        for pointer in POINTERS:
            for m in re.finditer(r"\b" + pointer + r"\s*=\s*([^;]*);", FUNCTIONS[function][1]):
                found[pointer] |= {w for w in re.findall(r"[A-Za-z_]\w*", m.group(1)) if w in DATA}
    return found


COMMON_MODELS, COMMON_UNITS = table("g_commonModelTypes"), table("g_commonUnitTypes")


def entity_functions(tables, pool, kind, subtype):
    """The function each entity of a spawn row runs, from the stage's tables"""
    found = set()
    if pool is None or kind is None:
        return found
    pick = {0x20: ("g_actorTypes", True), 0x60: ("g_modelTypes", True), 0x40: ("g_objectTypes", False),
            0xA0: ("g_unitTypes", False), 0xE0: ("g_smallTypes", False)}
    if pool in pick:
        pointer, two_levels = pick[pool]
        for name in tables[pointer]:
            row = table(name)
            if kind < len(row) and row[kind]:
                subtypes = table(row[kind]) if two_levels else []
                if subtypes and subtype is not None and subtype < len(subtypes):
                    found.add(subtypes[subtype])
                elif row[kind] in FUNCTIONS:
                    found.add(row[kind])
    elif pool == 0x61 and kind < len(COMMON_MODELS) and COMMON_MODELS[kind]:
        subtypes = table(COMMON_MODELS[kind])
        found.add(subtypes[subtype] if subtypes and subtype < len(subtypes) else COMMON_MODELS[kind])
    elif pool == 0xA1 and kind < len(COMMON_UNITS):
        found.add(COMMON_UNITS[kind])
    return {f for f in found if f in FUNCTIONS}


def first_state(function):
    """An entity's function and its first state, which decides whether it stays"""
    found = {function}
    for r in references(function):
        rows = table(r) if r in DATA else []
        if rows and rows[0] in FUNCTIONS:
            found.add(rows[0])
    return found


def callees(function, depth):
    """The stage and scene functions a function calls, to a depth"""
    found, todo = set(), [(function, 0)]
    while todo:
        f, d = todo.pop()
        if f in found or f not in FUNCTIONS:
            continue
        found.add(f)
        if d < depth:
            todo += [(r, d + 1) for r in references(f) if r in FUNCTIONS and r not in DISPATCH and
                     FUNCTIONS[r][0].startswith(("stage/", "scene/"))]
    return found


def everything_from(roots):
    """Every function reached from roots, through calls, tables and the events they start by number"""
    events = table("g_eventScenes")
    found, seen, todo = set(), set(), list(roots)
    while todo:
        x = todo.pop()
        if x in found or x in seen or x in DISPATCH:
            continue
        if x in FUNCTIONS:
            found.add(x)
            todo += [r for r in references(x) if r in FUNCTIONS or r in DATA]
            for a in arguments(FUNCTIONS[x][1], "StartEventScene") + arguments(FUNCTIONS[x][1], "SetupEventScene"):
                v = value(a)
                if v is not None and v < len(events) and events[v]:
                    todo.append(events[v])
        elif x in DATA:
            seen.add(x)
            todo += [w for w in re.findall(r"[A-Za-z_]\w*", DATA[x]) if w in FUNCTIONS or w in DATA]
    return found


STORY_READ = re.compile(r"\b(?:g_storyProgress|(?:\w+(?:\.|->))*storyProgress)\b")


def story_cuts(functions):
    """The story values the functions compare against, as the first value of each new side"""
    cuts = set()
    for function in functions:
        body = FUNCTIONS[function][1]
        local = set(re.findall(r"\b(\w+)\s*=\s*(?:\([^)]*\)\s*)?" + STORY_READ.pattern + r"\s*;", body))
        subject = STORY_READ.pattern if not local else "(?:" + STORY_READ.pattern + "|" + "|".join(local) + r"\b)"
        compared = r"\s*\)?\s*(==|!=|<=|>=|<|>)\s*\(?(?:\([\w ]+\))?\s*(0x[0-9A-Fa-f]+|\d+|'\\[abv]')"
        for m in re.finditer(subject + compared, body):
            op, number = m.group(1), m.group(2)
            number = {"'\\a'": 7, "'\\b'": 8, "'\\v'": 11}.get(number) if number.startswith("'") else int(number, 0)
            if number is None:
                continue
            cuts |= {number, number + 1} if op in ("==", "!=") else {number + (op in ("<=", ">"))}
        for variable in local:
            for m in re.finditer(r"switch\s*\(\s*" + variable + r"\s*\)\s*\{", body):
                cases = re.findall(r"case\s+(0x[0-9A-Fa-f]+|\d+)\s*:", body[m.end():])
                cuts |= {int(c, 0) + d for c in cases for d in (0, 1)}
    return cuts


def advance_guard(function):
    """Flags the condition around a function's IncrementSceneCommandCounter call needs set"""
    body = FUNCTIONS[function][1]
    at = body.find("IncrementSceneCommandCounter(")
    found = set()
    conditions = [m for m in re.finditer(r"if\s*\(", body[:at])]
    if not conditions:
        return found
    m = conditions[-1]
    depth, j = 0, m.end() - 1
    while j < len(body):
        depth += {"(": 1, ")": -1}.get(body[j], 0)
        if depth == 0:
            break
        j += 1
    condition = body[m.end():j]
    for t in re.finditer(r"(!\s*)?IsGameFlagSet\s*\(([^)]*)\)(\s*==\s*0)?", condition):
        if not t.group(1) and not t.group(3) and value(t.group(2)) is not None:
            found.add(value(t.group(2)))
    for variable in set(re.findall(r"\b([a-z]\w*)\b", condition)):
        assigned = re.findall(r"\b" + variable + r"\s*=\s*IsGameFlagSet\s*\(([^)]*)\)", body[:m.start()])
        negative = re.search(r"!\s*" + variable + r"\b|\b" + variable + r"\s*==\s*0", condition)
        if assigned and not negative and value(assigned[-1]) is not None:
            found.add(value(assigned[-1]))
    return found


def chapters():
    """For each chapter after the first: the flags the story's own events set and clear on the way there"""
    events = table("g_eventScenes")
    result = []
    for kind, function in ADVANCES:
        roots, followed = [function], [function]
        if kind == "event":
            for number, event in enumerate(events):
                if event and event != "PlayStageEventScene" and function in everything_from([event]):
                    roots.append(event)
                    followed.append(f"event {number:X}")
        reached = everything_from(roots) if kind != "world map" else {function}
        sets = {v for f in reached for v in flags(f, "SetGameFlag") | flags(f, "SetGameFlagAndAppendToLog")}
        clears = {v for f in reached for v in flags(f, "ClearGameFlag")}
        sets |= advance_guard(function)
        kept = lambda v: v < 0x200 or 0x380 <= v < 0x480
        result.append((sorted(v for v in sets - clears if kept(v)), sorted(v for v in clears if kept(v)),
                       ", ".join(followed)))
    return result


def visits():
    """(stage, area, story, flags, why) for every visit"""
    stage_tables = {t: table(t) for t in ("g_stageFileChoosers", "g_stageSetups", "g_enterAreaByStage",
                                          "g_stageUpdaters")}
    last = len(ADVANCES)
    found = []
    for stage, (chooser, setup, enter, updater) in enumerate(zip(*stage_tables.values())):
        tables = setup_tables(setup)
        spawns = re.search(r"(g_\w+AreaEntities)\[", FUNCTIONS[enter][1])
        if not spawns:
            sys.exit(f"No spawn lists found for stage {stage:02X} ({enter})")
        lists = table(spawns.group(1))
        stage_wide = callees(chooser, 2) | callees(setup, 2) | callees(enter, 2)
        by_story = [t for t in re.findall(r"\b(g_\w+)\b", FUNCTIONS[updater][1]) if len(table(t)) >= 10 and
                    all(r is None or r in DATA for r in table(t))]
        by_area = [t for t in re.findall(r"\b(g_\w+)\b", FUNCTIONS[updater][1]) if table(t) and
                   all(r is None or r in FUNCTIONS for r in table(t))]
        groups = [table(g) for g in tables["g_stageSpawnGroups"]]
        first_story = None
        if by_story:
            rows = table(by_story[0])
            active = [k for k, row in enumerate(rows[:last + 1]) if row and
                      any(f and not NOTHING.search(f) for f in table(row))]
            first_story = min(active) if active else None
        for area, spawn_list in enumerate(lists):
            if not spawn_list:
                continue
            entities = set()
            for row in spawn_rows(spawn_list):
                entities |= entity_functions(tables, *row)
            for trigger_table in tables["g_stageSpawnTriggers"]:
                triggers = table(trigger_table)
                for item in entries(triggers[area]) if area < len(triggers) and triggers[area] else []:
                    numbers = [value(x) for x in item.strip("{} ").split(",")]
                    if len(numbers) > 2 and numbers[0] not in (None, 0xFF) and numbers[2] is not None:
                        for group in groups:
                            if 0 <= numbers[2] < len(group) and group[numbers[2]]:
                                for row in spawn_rows(group[numbers[2]]):
                                    entities |= entity_functions(tables, *row)
            updates = []
            for k in range(last + 1):
                if by_story:
                    rows = table(by_story[0])
                    row = table(rows[k]) if k < len(rows) and rows[k] else []
                    updates.append(row[area] if area < len(row) else None)
                elif by_area:
                    row = table(by_area[0])
                    updates.append(row[area] if area < len(row) else None)
                else:
                    updates.append(updater)
            deciding = set(stage_wide)
            for update in set(updates) - {None}:
                deciding |= callees(update, 1)
            for entity in entities:
                deciding |= first_state(entity)
            cuts = sorted(story_cuts(deciding))
            classes = defaultdict(list)
            for k in range(last + 1):
                classes[(updates[k], tuple(k >= c for c in cuts))].append(k)
            kept = []
            for (update, _), stories in classes.items():
                quiet = update is None or NOTHING.search(update)
                if quiet and first_story is not None and max(stories) < first_story and len(classes) > 1:
                    continue
                kept.append((max(stories) if quiet or min(stories) == 0 else min(stories), update))
            for story, update in sorted(kept):
                if (stage, story, None) not in PAIRED_ONLY and (stage, story, area) not in PAIRED_ONLY:
                    found.append((stage, area, story, [], update or "no area update"))
            for pair_stage, pair_areas, story, pair_flags, why in PAIRINGS:
                if pair_stage == stage and (pair_areas is None or area in pair_areas):
                    found.append((stage, area, story, pair_flags, why))
    return found


def c_string(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def main():
    chapter_rows = chapters()
    visit_rows = visits()
    if any(len(f) > 4 for _, _, _, f, _ in visit_rows) or any(len(s) > 6 or len(c) > 6 for s, c, _ in chapter_rows):
        sys.exit("A visit or chapter has more flags than story_visits.h holds")
    if any(0 in f for _, _, _, f, _ in visit_rows) or any(0 in s or 0 in c for s, c, _ in chapter_rows):
        sys.exit("Flag 0 would end a list early")
    if len(chapter_rows) + 1 != len(table("g_worldMapLocations")):
        sys.exit("The chapters don't match g_worldMapLocations, which STORY_CHAPTERS in story_visits.h counts")
    lines = ["/* Made by tools/make_story_visits.py from the game code. Don't edit. */",
             '#include "game_platform/generated/story_visits.h"', "",
             "/* Each chapter after the first, as the story's own events make it from the one before */",
             "const StoryChapter g_storyChapters[STORY_CHAPTERS] = {",
             "    {{0}, {0}, \"\"},"]
    for sets, clears, followed in chapter_rows:
        lines.append(f"    {{{{{', '.join(f'0x{v:03X}' for v in sets) or '0'}}}, "
                     f"{{{', '.join(f'0x{v:03X}' for v in clears) or '0'}}}, {c_string(followed)}}},")
    lines += ["};", "", f"const StoryVisit g_storyVisits[{len(visit_rows)}] = {{"]
    for stage, area, story, pair_flags, why in visit_rows:
        listed = ", ".join(f"0x{v:03X}" for v in pair_flags) or "0"
        lines.append(f"    {{0x{stage:02X}, {area}, {story}, {{{listed}}}}}, /* {why} */")
    lines += ["};", f"const int g_storyVisitCount = {len(visit_rows)};", ""]
    OUTPUT.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print(f"{OUTPUT.relative_to(ROOT)}: {len(visit_rows)} visits, {len(chapter_rows)} chapter steps")


if __name__ == "__main__":
    main()
