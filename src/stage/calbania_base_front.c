#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_pool_allocation_views.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calbania_base_front_stage.h"
#include "calbania_plains_stage.h"
#include "drache_ships.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "map_streams.h"
#include "player_input_views.h"
#include "save_state_views.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "sera.h"
#include "mission_banner_dialogues.h"
#include "entity_dispatch.h"
#include "sound_names.h"
#include "calbania_island_map.h"

/* 0x800E7FC8 */
void UpdateCalbaniaBaseFront_FrontOfBase_Story9To16(StageEventState *state)
{
    int flagSet;
    flagSet = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (flagSet != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    flagSet = IsGameFlagSet(FLAG_GLYDES_BASE_PILOTS_DEFEATED);
    if (flagSet != 0) {
        StartEventScene(EVENT_SCENE_CALBANIA_26);
        ClearGameFlag(FLAG_GLYDES_BASE_PILOTS_DEFEATED);
    }
}

/* 0x800E8020 */
void UpdateCalbaniaBaseFront_FrontOfBase_Story17To18(StageEventState *state)
{
    unsigned step = state->step;
    uint8_t oldStep;
    switch (step) {
        case 0:
            SpawnStageEntities(g_calbaniaBaseFrontLateEntities, 4);
            oldStep = state->step;
            state->step = (uint8_t)(oldStep + 1);
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_ELYSIUM_SHUTTLE_BAY_SCENE_SEEN) &&
                IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_GO_TO_ELYSIUM_CHOSEN) && g_dialogueEvent.active == 0) {
                StartEventScene(EVENT_SCENE_CALBANIA_69);
                return;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800FB674 */
void CalbaniaBaseFrontSpawner_Variant3(SmallEntity *self)
{
    switch (self->phase) {
        case 0:
            if (SMALL_SPAWNER_DATA(self)->extra.actors.actorA != 0 &&
                (signed char)g_actors[SMALL_SPAWNER_DATA(self)->extra.actors.actorA - ACTOR_FIRST_INDEX]
                        .spawn.settings.spawnSetting != 0) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED);
                self->phase = 1;
            }
            break;
        case 1:
            if (g_eventSceneFlags == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E7558 */
void SetupCalbaniaBaseFront(void)
{
    unsigned i;
    g_actorTypes = g_calbaniaBaseFrontActorTypes;
    g_modelTypes = g_calbaniaBaseFrontModelTypes;
    g_objectTypes = g_calbaniaBaseFrontObjectTypes;
    g_unitTypes = g_calbaniaBaseFrontUnitTypes;
    g_smallTypes = g_calbaniaBaseFrontSmallTypes;
    g_stageSpawnTriggers = g_calbaniaBaseFrontSpawnTriggers;
    g_stageSpawnGroups = g_calbaniaBaseFrontSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = g_calbaniaBaseFrontCellZones;
    ResetSpawners(0x14);
    g_stageEventScenes = g_calbaniaBaseFrontEventScenes;
    g_stageVoiceClips = g_calbaniaBaseFrontVoiceClips;
    g_stageVoiceClipsHigh = g_calbaniaBaseFrontVoiceClipsHigh;
    if (g_storyProgress < 8u)
        SetupStageAudio(MUSIC_NONE, 0);
    else if (g_storyProgress == 8 && !IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED))
        SetupStageAudio(MUSIC_NONE, 0);
    else if (g_storyProgress == 9 && !IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_11_SEEN))
        SetupStageAudio(MUSIC_NONE, 0);
    else
        SetupStageAudio(MUSIC_CALBANIA_PLAINS_B, 0);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
}

/* 0x800E7708 */
void EnterCalbaniaBaseFrontArea(int mode)
{
    LoadMapRenderHeader(&g_calbaniaBaseFrontMapTileTextures, g_calbaniaBaseFrontAreaFogLevels,
                        &g_calbaniaBaseFrontAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calbaniaBaseFrontBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calbaniaBaseFrontBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calbaniaBaseFrontAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calbaniaBaseFrontAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalbaniaBaseFrontArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calbaniaBaseFrontAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.storyProgress < 8u)
        SelectSpecialWeaponMode(1);
    else if (g_gameplayState.storyProgress == 8 && !IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED))
        SelectSpecialWeaponMode(1);
    else
        SelectSpecialWeaponMode(0);
    if (g_gameplayState.location.bytes.area == 0) {
        g_minimapDrawer = DrawMinimapCalbaniaIsland;
        g_stageMapDrawer = DrawMapCalbaniaIsland;
    }
}

/* 0x800FAE1C */
void CalbaniaBaseFrontSpawner_Init(SmallEntity *self)
{
    SmallSpawnerData *spawnerData = SMALL_SPAWNER_DATA(self);
    ZeroWordRange(spawnerData, &self->data.words[1]);
    ENTITY_START_STATE(self, 1);
    spawnerData->extra.actors.actorA = 0;
    spawnerData->extra.actors.actorB = 0;
    CalbaniaBaseFrontSpawner_RunVariant(self);
}

/* 0x800FB450 */
void CalbaniaBaseFrontSpawner_Variant2(SmallEntity *self)
{
    uint8_t phase;
    int flagSet;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            if ((uint16_t)(g_player.position.components.x.parts.units + 0xec89U) <= 0x300 &&
                (uint16_t)(g_player.position.components.z.parts.units + 768U) <= 1024 &&
                *(signed char *)&g_player.airborne == 0) {
                if (data->extra.actors.actorA != 0 &&
                    g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].moveHeading != 0) {
                    SetGameFlag(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                } else if (data->extra.actors.actorB != 0 &&
                           g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].moveHeading != 0) {
                    SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED);
                } else {
                    flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                    if (flagSet == 0)
                        return;
                    flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED);
                    if (flagSet == 0)
                        return;
                }
                g_playerInteractTarget = 0;
                g_playerCarryFlags = 0;
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
                self->phase = 1;
            }
            break;
        case 1:
            *(uint32_t *)&g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].state = 3;
            *(uint32_t *)&g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].state = 3;
            self->phase = 2;
        case 2:
            if (g_eventSceneFlags == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800FB72C */
void SpawnFixedActorGroup(SmallEntity *self)
{
    Actor *actor;
    int i;
    i = 1;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontActorSpawns[i].spawn.spawnFlags;
            *(uint32_t *)&actor->type = *(uint32_t *)&g_calbaniaBaseFrontActorSpawns[i].spawn.type;
            actor->spawn.spawnSettings = *(uint32_t *)&g_calbaniaBaseFrontActorSpawns[i].spawn.settings;
            actor->position.components.x.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontActorSpawns[i].spawn.heading;
            actor->spawn.spawnSettings = 0;
        }
    } while (i != 0);
    i = 6;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontLaterActorSpawns[i].spawn.spawnFlags;
            *(uint32_t *)&actor->type = *(uint32_t *)&g_calbaniaBaseFrontLaterActorSpawns[i].spawn.type;
            actor->spawn.spawnSettings = *(uint32_t *)&g_calbaniaBaseFrontLaterActorSpawns[i].spawn.settings;
            actor->position.components.x.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontLaterActorSpawns[i].spawn.heading;
            actor->spawn.spawnSettings = 0;
        }
    } while (i != 0);
}

/* 0x800E7BD4 */
void UpdateCalbaniaBaseFront_FrontOfBase_Story8(StageEventState *state)
{
    int result;
    result = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (result != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (g_gameplayState.storyProgress == 8) {
        switch (g_stageEventState.step) {
            case 0:
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                STAGE_EVENT_SET_STEP(&g_stageEventState, 1);
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_FIRST_GROUP_SPAWNED);
                if (result != 0) {
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 2);
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_ONE_ARRIVED);
                if (result != 0) {
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 3);
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
                if (result != 0) {
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 4);
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED);
                if (result != 0) {
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 5);
                    return;
                }
                break;
            case 1:
                switch (g_stageEventState.subStep) {
                    case 0:
                        result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_FIRST_GROUP_SPAWNED);
                        if (result != 0) {
                            StartEventScene(EVENT_SCENE_CALBANIA_1D);
                            g_stageEventState.subStep = 1;
                        }
                        return;
                    case 1:
                        PlaySoundAlways(MUSIC_CALBANIA_BASE_FRONT_MISSION);
                        g_stageEventState.subStep = 2;
                    case 2:
                        result = CalbaniaBaseFront_PlayBannerDialogue(&g_stageEventState);
                        if (result != 0) {
                            STAGE_EVENT_SET_STEP(&g_stageEventState, 0x102);
                        }
                        return;
                    default:
                        return;
                }
            case 2:
                if (g_stageEventState.subStep == 0) {
                    PlaySoundAlways(MUSIC_CALBANIA_BASE_FRONT_MISSION);
                    g_stageEventState.subStep = 1;
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_ONE_ARRIVED);
                if (result != 0) {
                    StartEventScene(EVENT_SCENE_CALBANIA_1E);
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 3);
                    return;
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
                if (result != 0) {
                    SetGameFlag(FLAG_CALBANIA_BASE_FRONT_ONE_ARRIVED);
                    StartEventScene(EVENT_SCENE_CALBANIA_1F);
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 4);
                    return;
                }
                break;
            case 3:
                if (g_stageEventState.subStep == 0) {
                    PlaySoundAlways(MUSIC_CALBANIA_BASE_FRONT_MISSION);
                    g_stageEventState.subStep = 1;
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
                if (result != 0) {
                    StartEventScene(EVENT_SCENE_CALBANIA_1F);
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 4);
                    return;
                }
                break;
            case 4:
                if (g_stageEventState.subStep == 0) {
                    PlaySoundAlways(MUSIC_CALBANIA_BASE_FRONT_MISSION);
                    g_stageEventState.subStep = 1;
                }
                result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED);
                if (result != 0) {
                    StartEventScene(EVENT_SCENE_CALBANIA_20);
                    STAGE_EVENT_SET_STEP(&g_stageEventState, 5);
                    return;
                }
                break;
            case 5:
                SpawnStageEntities(g_calbaniaBaseFrontStory8Entities, 1);
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                result = IsGameFlagSet(FLAG_GLYDES_BASE_A_ENEMIES_DEFEATED);
                if (result != 0) {
                    SetMapPieceState(g_mapCells[70 - g_mapCellMinX + g_mapCellCountX * (63 - g_mapCellMinZ)].attribute,
                                     1);
                }
                STAGE_EVENT_SET_STEP(&g_stageEventState, 6);
        }
    }
}

extern SmallEntityFunc g_calbaniaBaseFrontSpawnerRunVariantSteps[];

/* 0x800FAE6C */
void CalbaniaBaseFrontSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_calbaniaBaseFrontSpawnerRunVariantSteps, step)(self);
}

extern SmallEntityFunc g_calbaniaBaseFrontSpawnerStates[];

/* 0x800FADE0 */
void UpdateCalbaniaBaseFrontSpawner(SmallEntity *self)
{
    g_calbaniaBaseFrontSpawnerStates[self->state](self);
}
