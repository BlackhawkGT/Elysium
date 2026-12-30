#include "angles.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "icefield_stage.h"
#include "main_resource_updates.h"
#include "map_streams.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* clang-format off */
/* 0x800F2C64 */
EntitySpawn g_icefieldBArea0MessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_B_NOTHING_LEFT, 0, 18, 0 }, 0, -1, -9728, 0x143 }, /* message trigger */
};
/* clang-format on */

/* clang-format off */
/* 0x800F2B60 */
EntitySpawn g_icefieldBSnowlbits[6] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3988,  -802,   -47, 2048 }, /* Snowlbit */
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3923,  -862, -2885, 2048 }, /* Snowlbit */
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3621,  -808, -2664, 2048 }, /* Snowlbit */
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3741, -1230, -6026, 2048 }, /* Snowlbit */
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3342, -1318, -6460, 2048 }, /* Snowlbit */
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 3802, -1511, -7266, 2048 }, /* Snowlbit */
};
/* clang-format on */

/* clang-format off */
/* 0x800F2C28 */
EntitySpawn g_icefieldBSnowstormOverlay[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x09, 0, 0, 0, { 1, 0, 0, 0 }, 0, -1, 0, 0 },
};
/* clang-format on */

/* 0x800E75F4 */
void PrepareIcefieldB_Area(void)
{
    if (g_storyProgress < 2)
        SetAreaAutoNav(1, g_icefieldBEarlyAutoNavAreas, g_icefieldBEarlyAutoNavExits);
    else
        SetAreaAutoNav(1, g_icefieldBLateAutoNavAreas, g_icefieldBLateAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
}

/* 0x800E7654 */
void UpdateIcefieldB(void)
{
    SceneStateCallback **areaUpdates = g_icefieldBAreaUpdates;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaUpdates[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E72F4 */
void SetupIcefieldB(void)
{
    unsigned i;
    g_actorTypes = g_icefieldBActorTypes;
    g_modelTypes = g_icefieldBModelTypes;
    g_objectTypes = g_icefieldBObjectTypes;
    g_unitTypes = g_icefieldBUnitTypes;
    g_smallTypes = g_icefieldBSmallTypes;
    g_stageSpawnTriggers = g_icefieldBSpawnTriggers;
    g_stageSpawnGroups = g_icefieldBSpawnGroups;
    g_stageEncounters = &g_icefieldBEncounters;
    g_areaSignals = g_icefieldBAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x10);
    g_stageEventScenes = g_icefieldBEventScenes;
    g_stageVoiceClips = g_icefieldBVoiceClips;
    g_stageVoiceClipsHigh = g_icefieldBVoiceClipsHigh;
    if (g_storyProgress <= 1u) {
        SetupStageAudio(MUSIC_FORBIDDEN_ISLAND, AUDIO_MODE_EXTRA_EFFECT_VOICE);
        PlaySoundAlways(SOUND_ICEFIELD_AMBIENCE);
    } else
        SetupStageAudio(MUSIC_FORBIDDEN_ISLAND_CALM, AUDIO_MODE_EXTRA_EFFECT_VOICE);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapForbiddenIsland;
    g_stageMapDrawer = DrawMapForbiddenIsland;
}

/* 0x800E749C */
void EnterIcefieldB_Area(int mode)
{
    void *resource;
    LoadMapRenderHeader(&g_icefieldAMapTileTextures, g_icefieldBFogLevels,
                        &g_icefieldBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_icefieldBBackgroundLayers[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.storyProgress <= 1u)
        resource = g_icefieldBOpeningBackdrops[g_gameplayState.location.bytes.area];
    else
        resource = g_icefieldBBackdrops[g_gameplayState.location.bytes.area];
    SetBackgroundGradient(resource);
    SpawnAreaEntities((const struct Descriptor *)g_icefieldBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_icefieldBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareIcefieldB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_icefieldBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E76C4 */
void UpdateIcefieldB_Area0_Story1(StageEventState *state)
{
    EntitySpawn *descriptors;
    Player *player;
    short *triggerZ;
    short i;
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_icefieldBArea0Story1MessageTrigger, 1);
            if (IsGameFlagSet(FLAG_ICEFIELD_SNOWSTORM_SHOWN) == 0) {
                SpawnStageEntities(g_icefieldBSnowstormOverlay, 1);
                SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
            }
            state->step++;
        case 1:
            if (IsGameFlagSet(FLAG_ICEFIELD_B_SCENE_2A_SEEN) != 0) {
                SpawnStageEntities(g_icefieldBSnowlbits, 6);
                state->step = -1;
                return;
            }
            if (g_player.position.components.z.parts.units >= 1280) {
                StartEventScene(EVENT_SCENE_FORBIDDEN_ISLAND_2A);
                SetGameFlag(FLAG_ICEFIELD_B_SCENE_2A_SEEN);
                state->step++;
                return;
            }
            i = 0;
            player = &g_player;
            triggerZ = g_icefieldBPohLines;
            descriptors = g_icefieldBPohs;
            for (i = 0; i < 4; i++) {
                if (((state->subPhase >> i) & 1) == 0 && player->position.components.z.parts.units > triggerZ[i]) {
                    SpawnStageEntities((void *)(i * sizeof(EntitySpawn) + (uintptr_t)descriptors), 1);
                    state->subPhase |= 1 << i;
                }
            }
            return;
        case 2:
            if (IsGameFlagSet(FLAG_ICEFIELD_B_SCENE_2A_SEEN) != 0 && g_eventSceneFlags == 0) {
                SpawnIcefieldMessageTrigger(MESSAGE_ICEFIELD_B_REAVERBOT_CLOSING_IN, 2, 0);
                state->step++;
                return;
            }
            break;
        case 3:
            if ((state->entities[0].header->flags & ENTITY_ACTIVE) == 0) {
                SetGameFlag(FLAG_ICEFIELD_B_MESSAGE_DONE);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
                state->entities[1].header->state = 2;
                state->entities[2].header->state = 2;
                SpawnStageEntities(g_icefieldBSnowlbits, 6);
                state->step = -1;
            }
    }
}

/* 0x800E7918 */
void UpdateIcefieldB_Area0_Story2To20(void)
{
    SpawnStageEntities(g_icefieldBArea0MessageTrigger, 1);
}
