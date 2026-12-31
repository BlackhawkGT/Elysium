#include "area_spawn_scripts.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_loading.h"

/* The first time, spawns only the first entity and starts the scene; after that, spawns the area's entities. */
#define DEFINE_FIRST_SCENE_AREA_SCRIPT(fn, sceneSeenFlag, entities, count, scene) \
    void fn(StageEventState *state)                                               \
    {                                                                             \
        uint8_t step;                                                             \
        if (state->step == 0) {                                                   \
            if (!IsGameFlagSet(sceneSeenFlag)) {                                  \
                SpawnStageEntities(entities, 1);                                  \
                SetGameFlag(sceneSeenFlag);                                       \
                StartEventScene(scene);                                           \
                return;                                                           \
            }                                                                     \
            SpawnStageEntities(entities, count);                                  \
            step = state->step;                                                   \
            state->step = (uint8_t)(step + 1);                                    \
        }                                                                         \
    }

/* 0x800E7620 */
DEFINE_FIRST_SCENE_AREA_SCRIPT(UpdateCalbaniaPlainsC_Area0_Story8, FLAG_CALBANIA_PLAINS_C_SCENE_57_SEEN,
                               g_stageAreaSpawnPair, 2, EVENT_SCENE_CALBANIA_PLAINS_C_57)

/* 0x800E7664 */
DEFINE_FIRST_SCENE_AREA_SCRIPT(UpdatePoktePlainsArea0_Story3, FLAG_POKTE_PLAINS_SCENE_56_SEEN,
                               g_poktePlainsArea0Entities, 6, EVENT_SCENE_POKTE_PLAINS_56)

/* 0x800E727C */
void PrepareCalincaIslandArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_calincaIslandAutoNavAreas, g_calincaIslandAutoNavExits);
}

/* 0x800E794C */
void UpdateNinoShipDock_FlyingShipDock_Story7To8(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SpawnStageEntities(g_flyingShipDockAirshipEntities, 2);
        SpawnStageEntities(g_flyingShipDockExtraEntities, 1);
        STAGE_EVENT_SET_STEP(state, 1);
    }
}

/* 0x800E7ACC */
void UpdateNinoShipDock_FlyingShipDock_Story10To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SpawnStageEntities(g_flyingShipDockAirshipEntities, 2);
        SpawnStageEntities(g_flyingShipDockExtraEntities, 1);
        STAGE_EVENT_SET_STEP(state, 1);
    }
}

/* 0x800E78CC */
void ResetStageAreaEvents(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* clang-format off */
/* 0x800FEC2C */
EntitySpawn g_flyingShipDockAirshipEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00                   , 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1168, -1952, -1112, 2048 }, /* the Flutter */
    { ENTITY_ACTIVE | ENTITY_VISIBLE                          , 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -2048,  2048,    0 }, /* elevator (Flying Ship Dock) */
};
/* clang-format on */

/* clang-format off */
/* 0x800FED9C */
EntitySpawn g_flyingShipDockExtraEntities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, MESSAGE_NINO_SHIP_DOCK_DATA_ADVICE, MESSAGE_DATA_MENU }, -2304, -2048, -256, 1024 },
};
/* clang-format on */
