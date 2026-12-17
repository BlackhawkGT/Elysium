#include "event_timeline.h"
#include "game_functions.h"
#include "entity_spawn.h"
#include "scene_data.h"
#include "state_tables.h"
#include "scene_script.h"

void CalbaniaEvent1E_PlacePlayer(EventScene *scene);
void CalbaniaEvent1E_WalkPlayerForward(EventScene *scene);
void CalbaniaEvent1E_PlacePlayerWalkInAndFinish(EventScene *scene);

/* 0x80108814 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent1ETimeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent1E_PlacePlayer),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent1E_WalkPlayerForward),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent1E_PlacePlayerWalkInAndFinish),
    EVENT_END,
};

/* 0x8010875C */
EntitySpawn g_calbaniaEvent1EFirstTwin[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x43, 2, 0, 0, { 0, 0, 0, 0 }, 5268, -429, 1500, 3976 },
};

/* 0x80108770 */
EntitySpawn g_calbaniaEvent1ESecondTwin[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x43, 2, 1, 0, { 0, 0, 0, 0 }, 5268, -429, 1500, 3976 },
};

/* 0x80108784 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calbaniaEvent1ECameraScript[37] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(4579, -968, 1209),
    SCENE_CAMERA_ANGLE(1812, 4064, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_AT_CUE(1, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 100, 5026, -1512, 2238),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 100, 1956, 4650, 0),
    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(5361, -568, 380),
    SCENE_CAMERA_ANGLE(228, 4021, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent1ETimeline follows on the PS1 */
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1e_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1ECameraScript, sizeof(g_calbaniaEvent1ECameraScript)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1EFirstTwin, sizeof(g_calbaniaEvent1EFirstTwin)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1ESecondTwin, sizeof(g_calbaniaEvent1ESecondTwin)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1ETimeline, sizeof(g_calbaniaEvent1ETimeline)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1ECameraScript, sizeof(g_calbaniaEvent1ECameraScript)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1EFirstTwin, sizeof(g_calbaniaEvent1EFirstTwin)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1ESecondTwin, sizeof(g_calbaniaEvent1ESecondTwin)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1ETimeline, sizeof(g_calbaniaEvent1ETimeline)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1ECameraScript, sizeof(g_calbaniaEvent1ECameraScript)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1EFirstTwin, sizeof(g_calbaniaEvent1EFirstTwin)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1ESecondTwin, sizeof(g_calbaniaEvent1ESecondTwin)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1ETimeline, sizeof(g_calbaniaEvent1ETimeline)},
    {0},
};
