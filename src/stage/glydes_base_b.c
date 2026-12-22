#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calbania_island_map.h"
#include "callbacks.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "glydes_base_stage.h"
#include "libgpu.h"
#include "machine_functions.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "map_piece_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player_functions.h"
#include "player_struct.h"
#include "quailbon.h"
#include "quailbon_stage_tables.h"
#include "quailbon_target_cells.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "world_functions.h"

/* 0x800E8564 */
SmallEntity *SpawnGlydesBaseMessageTrigger(uint8_t showCondition, uint16_t message)
{
    SmallEntity *messageTrigger;
    if (g_playerLife < 0) {
        return 0;
    }
    messageTrigger = CreateSmallEntity();
    if (messageTrigger != 0) {
        messageTrigger->flags = 1;
        messageTrigger->type = 0x1b;
        messageTrigger->variant = showCondition;
        messageTrigger->extra.gameFlag = -0x1;
        messageTrigger->spawn.values.spawnValue = message;
        messageTrigger->spawn.settings.spawnSetting3 = 9;
    }
    return messageTrigger;
}

/* 0x800E73B4 */
void SetupGlydesBaseB(void)
{
    g_actorTypes = g_glydesBaseBActorTypes;
    g_modelTypes = g_glydesBaseBModelTypes;
    g_objectTypes = g_glydesBaseBObjectTypes;
    g_unitTypes = g_glydesBaseBUnitTypes;
    g_smallTypes = g_glydesBaseBSmallTypes;
    g_stageSpawnTriggers = g_glydesBaseBSpawnTriggers;
    g_stageSpawnGroups = g_glydesBaseBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_glydesBaseBAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x10);
    g_stageEventScenes = g_glydesBaseBEventScenes;
    g_stageVoiceClips = g_glydesBaseBVoiceClips;
    g_stageVoiceClipsHigh = g_glydesBaseBVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapCalbaniaIsland;
}

/* 0x800E75F4 */
void PrepareGlydesBaseB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    g_glydesBaseAreaTimer = 0;
}

/* 0x800E7B48 */
void UpdateGlydesBaseB_Area1(StageEventState *state)
{
    Actor *actor;
    int i;
    int k;
    switch (state->step) {
        case 0:
            if (g_glydesBaseArea1Visited == 0) {
                g_glydesBaseArea1Visited = 1;
                state->step = 1;
                StartEventScene(EVENT_SCENE_CALBANIA_23);
            }
            break;
        case 1:
            if (g_eventScene.flags != 0) {
                break;
            }
            state->step = 2;
            for (i = 0; i < 3; i++) {
                actor = CreateActor();
                if (actor != 0) {
                    actor->flags = 3;
                    actor->type = 0x2d;
                    actor->subtype = 1;
                    actor->variant = 0;
                    k = i * 3;
                    actor->position.components.x.parts.units = g_glydesBasePilotSpots[k++];
                    actor->position.components.y.parts.units = 0;
                    actor->position.components.z.parts.units = g_glydesBasePilotSpots[k++];
                    actor->rotation.heading = g_glydesBasePilotSpots[k];
                    g_glydesBasePilots[i] = actor;
                } else {
                    g_glydesBasePilots[i] = 0;
                }
            }
            actor = CreateActor();
            if (actor != 0) {
                actor->flags = 3;
                actor->type = 0x71;
                actor->subtype = 0;
                actor->variant = 0x80;
                actor->position.components.x.parts.units = 720;
                actor->position.components.y.parts.units = 0;
                actor->position.components.z.parts.units = 720;
                actor->rotation.heading = ANGLE_45;
            }
        case 2:
            for (i = 0; i < 3; i++) {
                actor = g_glydesBasePilots[i];
                if (actor != 0 && (actor->flags & 1) && *(uint16_t *)&actor->type == 0x12d) {
                    break;
                }
            }
            if (i == 3) {
                state->subStep = 40;
                state->step++;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 409, 0);
            }
            break;
        case 3:
            if (g_player.life >= 0 && --state->subStep == 0) {
                state->step++;
                SetGameFlag(FLAG_GLYDES_BASE_PILOTS_DEFEATED);
                SetGameFlag(0x670);
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_CALBANIA_24);
            }
            break;
    }
}

/* 0x800E7DC4 */
int GlydesBaseB_PlayBannerDialogue(StageEventState *state, int message)
{
    switch (state->subPhase) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, message);
            state->subPhase++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subPhase++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subPhase++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800E766C */
void UpdateGlydesBaseB_Area0(StageEventState *state)
{
    Actor *entityActor;
    Model *entityModel;
    EntityHeader *other;
    SmallEntity *messageTrigger;
    uint32_t i;

    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            if (g_eventScene.flags != 0) {
                return;
            }
            state->step++;
            PlaySoundAlways(MUSIC_QUAILBON_BATTLE);
            for (i = 0; i < 49; i++) {
                g_quailbonGrid[i] = g_quailbonGridStart[i];
            }
            for (i = 0; i < 4; i++) {
                entityModel = CreateStageModel();
                if (entityModel != 0) {
                    entityModel->flags = 3;
                    entityModel->type = 0x25;
                    entityModel->subtype = 0;
                    entityModel->variant = g_quailbonTargetVariants[i];
                    entityModel->statsRow = 0;
                    entityModel->position.components.x.parts.units = g_quailbonTargetSpots[i * 2];
                    entityModel->position.components.y.parts.units = 0;
                    entityModel->position.components.z.parts.units = g_quailbonTargetSpots[i * 2 + 1];
                    entityModel->rotation.heading = 0;
                    entityModel->spawn.settings.spawnSetting3 = 0;
                }
                g_quailbonTargets[i] = entityModel;
            }
            for (i = 0; i < 3; i++) {
                entityActor = CreateActor();
                if (entityActor != 0) {
                    entityActor->flags = 3;
                    entityActor->type = 0x38;
                    entityActor->subtype = i;
                    entityActor->variant = g_quailbonVariants[i];
                    entityActor->spawn.settings.spawnSetting4 = i;
                    entityActor->position.components.x.parts.units = g_quailbonSpots[i * 3];
                    entityActor->position.components.y.parts.units = 0;
                    entityActor->position.components.z.parts.units = g_quailbonSpots[i * 3 + 1];
                    entityActor->rotation.heading = g_quailbonSpots[i * 3 + 2];
                    QUAILBON_DATA(entityActor)->target = 0;
                }
                g_quailbons[i] = entityActor;
            }
        case 1:
            if (GlydesBaseB_PlayBannerDialogue(&g_stageEventState, MESSAGE_GLYDES_BASE_B_MISSION) == 0) {
                return;
            }
            state->step++;
            messageTrigger = SpawnGlydesBaseMessageTrigger(0xe, MESSAGE_GLYDES_BASE_B_HIGH_WINDOW);
            if (messageTrigger != 0) {
                messageTrigger->position.x = 1800;
            }
            break;
        case 2:
            break;
        default:
            return;
    }
    for (i = 0; i < 24; i += 3) {
        if (GetMapCellPieceFlags(g_mapCells[g_mapCellCountX * (g_quailbonGridBlockCells[i + 1] - g_mapCellMinZ) +
                                            (g_quailbonGridBlockCells[i] - g_mapCellMinX)]
                                     .attribute) != 0) {
            g_quailbonGrid[g_quailbonGridBlockCells[i + 2]] &= 0xfe;
        }
    }
    if (g_glydesBaseFirstHintShown == 0) {
        for (i = 0; i < 4; i++) {
            other = (EntityHeader *)g_quailbonTargets[i];
            if ((other->flags & 1) != 0 && other->type == 0x25 && other->state == 2) {
                break;
            }
        }
        if (i != 4) {
            g_glydesBaseFirstHintShown = 1;
            SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_B_CLIMB_TO_WINDOW);
        }
    }
    if (g_glydesBaseSecondHintShown == 0) {
        for (i = 0; i < 4; i++) {
            other = (EntityHeader *)g_quailbonTargets[i];
            if ((other->flags & 1) != 0 && other->type == 0x25 && other->variant == 2) {
                break;
            }
        }
        if (i == 4) {
            g_glydesBaseSecondHintShown = 1;
            messageTrigger = SpawnGlydesBaseMessageTrigger(0xe, MESSAGE_GLYDES_BASE_B_LOOK_IN_BUILDINGS);
            if (messageTrigger != 0) {
                messageTrigger->position.x = 150;
            }
        }
    }
    g_glydesBaseAreaTimer++;
    if (g_glydesBaseAreaTimer == 2700) {
        for (i = 0; i < 3; i++) {
            other = (EntityHeader *)g_quailbons[i];
            if ((other->flags & 1) != 0 && other->type == 0x38) {
                break;
            }
        }
        if (i != 3) {
            SpawnGlydesBaseMessageTrigger(0, MESSAGE_GLYDES_BASE_B_DEFENSES_FIRST);
        }
    }
}

/* 0x800F5BEC */
void UpdateGlydesBaseAlarm_GlydesBaseB(SmallEntity *self)
{
    SmallEffectData *data = SMALL_EFFECT_DATA(self);
    int pulse;
    uint32_t *orderingTable;
    uint32_t *packet;
    EntityPosition soundPosition;
    if (self->state == 0) {
        self->state++;
        data->extra.pulse.pulse = 0;
        data->extra.pulse.soundTimer = 0;
    }
    if (--data->extra.pulse.soundTimer == -1) {
        data->extra.pulse.soundTimer = 47;
        soundPosition.x.parts.units = 0;
        soundPosition.y.parts.units = -512;
        soundPosition.z.parts.units = 0;
        PlaySoundAt(SOUND_GLYDES_BASE_ALARM, &soundPosition);
    }
    packet = g_nextPacket;
    data->extra.pulse.pulse += 128;
    pulse = rcossin_tbl[(data->extra.pulse.pulse & 0xfff) * 2];
    pulse = (pulse << 6) >> 12;
    pulse += 80;
    pulse &= 0xff;
    orderingTable = &g_currentDrawBuffer->orderingTable[2];
    *packet = *orderingTable | 0x5000000;
    setXYWH((POLY_F4 *)packet, 0, 0, 320, 240);
    packet[1] = pulse | 0x2a000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 7;
    g_nextPacket = packet;
}

extern StageAreaUpdate g_glydesBaseBAreaUpdates[];

/* 0x800E7628 */
void UpdateGlydesBaseB(void)
{
    StageAreaUpdate *areaScripts = g_glydesBaseBAreaUpdates;
    areaScripts[g_currentArea](&g_stageEventState);
}

extern MapTileTextures g_glydesBaseBMapTileTextures;
extern uint32_t g_glydesBaseBFogLevels[];
extern MapRenderSettings g_glydesBaseBAreaDrawSettings[];
extern BackgroundLayerSettings **g_glydesBaseBBackgroundLayers[];
extern uint32_t *g_glydesBaseBBackdrops[];
extern EntitySpawn *g_glydesBaseBAreaEntities[];
extern AreaCamera g_glydesBaseBAreaCameras[];
extern AreaDoor *g_glydesBaseBAreaDoors[];

/* 0x800E74C4 */
void EnterGlydesBaseB_Area(int mode)
{
    LoadMapRenderHeader(&g_glydesBaseBMapTileTextures, g_glydesBaseBFogLevels,
                        &g_glydesBaseBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_glydesBaseBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_glydesBaseBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_glydesBaseBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_glydesBaseBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareGlydesBaseB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_glydesBaseBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
