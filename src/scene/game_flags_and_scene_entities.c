#include "controller.h"
#include "entity_removal.h"
#include "entity_spawn.h"
#include "event_scene_views.h"
#include "flag_names.h"
#include "game_flag_storage.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "packet_tags.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_event_reset.h"

/* 0x800C10D4 */
void ResetSceneRuntimeState(void)
{
    Player *player = &g_player;
    player->airborne = 0;
    player->onEntity = 0;
    player->previousTurnQuarter = 0;
    player->turnQuarter = 0;
    PLAYER_DATA(player)->velocity.vector.words.xy = 0;
    PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
    PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
    PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
    player->interactTarget = 0;
    player->carryFlags = 0;
    PLAYER_START_STATE(player, PLAYER_STATE_FREE);
    ResetSceneViewState();
}

/* 0x800C0208 */
void ResetStageEventState(int preserveReserved)
{
    unsigned i = 0;
    StageEventEntityTable *stage = &g_stageEventEntityTable;
    EventSceneResetWords *scene = (EventSceneResetWords *)&g_eventScene;

    if (!preserveReserved) {
        ClearGameFlagGroup(FLAG_GROUP_STAGE);
        ClearGameFlagGroup(FLAG_GROUP_DOORS);
    }
    *(uint32_t *)&g_stageEventEntityTable.event = 0;
    for (; i < 32; ++i)
        stage->event.entities[i].bytes = 0;
    stage->used = 0;
    scene->reset.flags = 0;
    scene->reset.step = 0;
    scene->reset.control = 0;
    scene->object.actorTimeData.actor.actorTime = 0;
    scene->object.counter = 0;
}

/* 0x800C04EC */
int IsGameFlagSet(unsigned index)
{
    uint8_t *flags = GameFlagByteToTest(index >> 3); /* PS1 wrap */
    uint8_t mask = (uint8_t)(1u << (index & 7));
    return (*flags & mask) != 0;
}

/* 0x800C0F48 */
void *SpawnEventEntity(const EntitySpawn *placement)
{
    void *entity = SpawnEntity(placement);
    if (entity != 0)
        g_eventScene.entitiesData.entities[placement->slot] = entity;
    return entity;
}

/* 0x800C0F90 */
void RemoveEventEntity(const EntitySpawn *placement)
{
    RemoveEntity(g_eventScene.entitiesData.headers[placement->slot]);
    g_eventScene.entitiesData.entities[placement->slot] = 0;
}

/* 0x800C0920 */
void RemoveStageEntities(void)
{
    StageEventEntityTable *stage = &g_stageEventEntityTable;
    unsigned i;
    for (i = 0; stage->used != 0; ++i) {
        uint32_t mask = 1u << i;
        if (stage->used & mask) {
            RemoveEntity(stage->event.entities[i].header);
            stage->event.entities[i].bytes = 0;
            stage->used &= ~mask;
        }
    }
}

/* 0x800C09C4 */
void RemoveStageEntity(unsigned index)
{
    StageEventEntityTable *stage = &g_stageEventEntityTable;
    if (index < 32) {
        uint32_t mask = 1u << index;
        if (stage->used & mask) {
            RemoveEntity(stage->event.entities[index].header);
            stage->event.entities[index].bytes = 0;
            stage->used &= ~mask;
        }
    }
}

/* 0x800C0FEC */
int TrySkipEventScene(void)
{
    EventScene *scene = &g_eventScene;
    if ((g_controller0.pressed & PAD_START) && !(scene->flags & EVENT_NEVER_SKIP))
        scene->skipRequested = 1;
    if (g_gameplayState.stateData.stateAndPhase == (3 | (2 << 8)) && *(uint16_t *)&g_screenFadeState.overlay == 0 &&
        scene->skipRequested != 0 && !(scene->flags & EVENT_SKIP_LOCKED)) {
        scene->flags |= EVENT_SKIPPED;
        return 1;
    }
    return 0;
}

/* 0x800C07F4 */
void *SpawnStageEntity(const EntitySpawn *placement)
{
    StageEventEntityTable *stage = &g_stageEventEntityTable;
    void *entity = SpawnEntity(placement);
    if (entity == 0)
        return 0;
    stage->event.entities[placement->slot].bytes = entity;
    stage->used |= 1u << placement->slot;
    return entity;
}

/* 0x800C0750 */
unsigned SpawnStageEntities(const EntitySpawn *descriptors, unsigned count)
{
    unsigned i = 0;
    StageEventEntityTable *stage = &g_stageEventEntityTable;

    for (; i < count; descriptors++, ++i) {
        void *entity = SpawnEntity(descriptors);
        if (entity == 0)
            break;
        stage->event.entities[descriptors->slot].bytes = entity;
        stage->used |= 1u << i;
    }
    return i;
}

/* 0x800C02B4 */
void ClearGameFlagGroup(uint32_t firstFlag)
{
    int flag;
    uint32_t *start;
    uint32_t *end;
    switch (firstFlag) {
        case 0:
            start = &g_gameFlagStorage.words[0];
            end = start + 71;
            break;
        case FLAG_GROUP_STORY_PART:
            start = &g_gameFlagStorage.words[0x2C];
            end = start + 7;
            break;
        case FLAG_GROUP_STAGE:
            start = &g_gameFlagStorage.words[0x34];
            end = start + 3;
            break;
        case FLAG_GROUP_DOORS:
            for (flag = 0x710; flag < 0x750; flag++) {
                ClearGameFlag(flag);
            }
            return;
        default:
            return;
    }
    ZeroWordRange(start, end);
}
