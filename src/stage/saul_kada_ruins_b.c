#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "saul_kada_group_triggers.h"
#include "saul_kada_ruins_abc.h"
#include "saul_kada_ruins_loading.h"
#include "saul_kada_ruins_map.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


extern ActorFunc *g_saulKadaRuinsBActorTypes[];
extern EventSceneStepFunc g_saulKadaRuinsAEventScenes[];
extern ModelFunc *g_saulKadaRuinsBModelTypes[];
extern StagePaletteFade g_saulKadaRuinsBPaletteFades[];
extern SmallEntityFunc g_saulKadaRuinsBSmallTypes[];
extern GroupSpawn *g_saulKadaRuinsBSpawnGroups[];
extern SpawnTrigger *g_saulKadaRuinsBSpawnTriggers[];
extern UnitFunc g_saulKadaRuinsBUnitTypes[];

extern EntitySpawn g_saulKadaRuinsBArea1Entities[1];

extern EntitySpawn g_saulKadaRuinsBArea7Entities[1];

/* 0x800E767C */
void PrepareSaulKadaRuinsB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_currentArea == 8) {
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        }
    }
    if (g_currentArea == 4 && IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_AREA4_BLOCK_DESTROYED) != 0) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
    }
}

/* 0x800E8388 */
uint32_t PlaySaulKadaRuinsB_MissionStart(StageEventState *state, int message)
{
    switch (state->phase) {
        case 0:
            ShowMissionBanner(84, 32, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, message);
            state->phase = 1;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->phase = 2;
            return 0;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->phase = 3;
                HideMissionBanner();
                g_player.controlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800E7524 */
void EnterSaulKadaRuinsB_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsBMapTileTextures,
                        g_currentArea == 0 ? g_saulKadaRuinsArea0FogLevels : g_saulKadaRuinsBFogLevels,
                        &g_saulKadaRuinsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSaulKadaRuinsB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_mapTileColorAdjust = UpdateSaulKadaRuinsSceneColors;
    g_areaDoors = g_saulKadaRuinsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800F9E24 */
void SaulKadaRuinsB_StartGroup2(SmallEntity *trigger)
{
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) &&
        IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
        return;
    }
    if (trigger->step != 0)
        return;
    if (SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet != 0)
        SpawnTriggerGroup(2);
    trigger->step = 1;
}

/* 0x800F9E94 */
void SaulKadaRuinsB_StartGroup3Or4(SmallEntity *spawner)
{
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) &&
        IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
        return;
    }
    if (spawner->step == 0) {
        if (SAUL_KADA_GROUP_TRIGGER_DATA(spawner)->startFlagSet == 0) {
            SpawnTriggerGroup(3);
        } else {
            SpawnTriggerGroup(4);
        }
        spawner->step = 1;
    }
}

/* 0x800E82BC */
void SpawnSaulKadaRuinsFlameSpray(uint16_t *spawnPoint, int pitch, int turn, int spawnSetting)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    short heading;
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = ENTITY_ACTIVE;
        object->spawnFlags |= 2;
        object->type = 5;
        object->variant = 0;
        object->position.components.x.parts.units = *spawnPoint;
        object->position.components.y.parts.units = spawnPoint[1];
        object->position.components.z.parts.units = spawnPoint[2];
        object->rotation.pitch = pitch;
        heading = spawnPoint[3] + (short)turn;
        object->rotation.roll = 0;
        object->spawn.values.spawnValue = 8;
        object->spawn.settings.spawnSetting4 = 0x12;
        object->rotation.heading = heading;
        object->spawn.settings.spawnSetting3 = spawnSetting;
        object->velocity.z = -704;
        object->sizeGrowthData.sizeGrowth = 0;
        object->moveHeading = 0x70;
    }
}

/* 0x800E70F8 */
void SetupSaulKadaRuinsB(void)
{
    g_actorTypes = g_saulKadaRuinsBActorTypes;
    g_modelTypes = g_saulKadaRuinsBModelTypes;
    g_objectTypes = g_saulKadaRuinsBObjectTypes;
    g_unitTypes = g_saulKadaRuinsBUnitTypes;
    g_smallTypes = g_saulKadaRuinsBSmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsBSpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_saulKadaRuinsBSaulKadaRuinsAreaSignals;
    g_stagePaletteFades = g_saulKadaRuinsBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_saulKadaRuinsAEventScenes;
    g_stageVoiceClips = g_saulKadaRuinsVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaRuinsVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 1);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

/* 0x800E7AD8 */
void UpdateSaulKadaRuinsB_Area2_Story13(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_saulKadaRuinsBArea2MessageTrigger, 1);
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED)) {
                SpawnStageEntities(g_saulKadaRuinsBArea2Flames, 1);
            }
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
                SpawnStageEntities(g_saulKadaRuinsBArea2Flames + 1, 1);
            }
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            state->step = 1;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) &&
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
                SpawnStageEntities(g_saulKadaRuinsBArea2SecondMessageTrigger, 1);
                ClearGameFlag(FLAG_DOOR_LOCKED(4));
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E81E0 */
void UpdateSaulKadaRuinsB_Area2_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(4));
        SpawnStageEntities(g_saulKadaRuinsBArea2Flames, 1);
        SpawnStageEntities(g_saulKadaRuinsBArea2Flames + 1, 1);
        state->step++;
    }
}

/* 0x800E7EDC */
void UpdateSaulKadaRuinsB_Area8_Story13(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
                SpawnStageEntities(g_saulKadaRuinsBArea8Units, 3);
                state->step = 3;
            } else {
                if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_INTRO_SEEN)) {
                    StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_40);
                    SetGameFlag(FLAG_SAUL_KADA_RUINS_B_BOSS_INTRO_SEEN);
                    ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                    ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                    state->step = 1;
                    return;
                }
                SpawnStageEntities(g_saulKadaRuinsBArea8BossFight, 6);
                state->step = 1;
            }
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON)) {
                if (g_player.position.components.z.parts.units <= 2048) {
                    StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_2E);
                    return;
                }
            } else {
                if (PlaySaulKadaRuinsB_MissionStart(state, MESSAGE_SAUL_KADA_RUINS_B_MISSION)) {
                    state->step = 2;
                    state->phase = 0;
                }
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_41);
                state->step = 3;
                return;
            }
            break;
    }
    switch (state->subPhase) {
        case 0:
            if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
                if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON)) {
                    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
                        ClearGameFlag(FLAG_DOOR_DISABLED(9));
                        ClearGameFlag(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
                        g_areaTransition.state = 1;
                        StartEventScene(EVENT_SCENE_STAGE_SCENE);
                        return;
                    }
                    if (state->subStep == 0) {
                        BeginDialogueAtPosition(0, 0, 1, 0, MESSAGE_SAUL_KADA_RUINS_B_GO_OUTSIDE_ASK);
                        state->subStep++;
                        return;
                    }
                    if (g_dialogueEvent.active == 0) {
                        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_GO_OUTSIDE_CHOSEN)) {
                            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
                            state->subPhase = 1;
                            return;
                        }
                        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                        state->subStep = 0;
                        return;
                    }
                } else {
                    StartEventScene(EVENT_SCENE_STAGE_SCENE);
                }
            }
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
                ClearGameFlag(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
                ClearGameFlag(FLAG_SAUL_KADA_RUINS_B_GO_OUTSIDE_CHOSEN);
                ClearGameFlag(FLAG_DOOR_DISABLED(9));
                g_areaTransition.state = 1;
                state->subStep = 0;
                state->subPhase = 0;
                StartEventScene(EVENT_SCENE_STAGE_SCENE);
                return;
            }
            break;
    }
}

/* 0x800E8270 */
void UpdateSaulKadaRuinsB_Area8_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaRuinsBArea8Units, 3);
        state->step++;
    }
}

/* 0x800E79AC */
void UpdateSaulKadaRuinsB_Area0_Story13(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND)) {
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_FLAMES_LIT)) {
                if (g_playerPosZ.parts.units < -6144) {
                    SpawnStageEntities(g_saulKadaRuinsBArea0RuinsDSideRespawners, 3);
                } else {
                    SpawnStageEntities(g_saulKadaRuinsBArea0Area1SideRespawners, 3);
                }
            }
        } else {
            if (g_playerPosZ.parts.units < -6144) {
                SpawnStageEntities(g_saulKadaRuinsBArea0RuinsDSideRespawners, 3);
            } else {
                SpawnStageEntities(g_saulKadaRuinsBArea0Area1SideRespawners, 3);
            }
        }
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E816C */
void UpdateSaulKadaRuinsB_Area0_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        if (g_playerPosZHigh16 < -6144) {
            SpawnStageEntities(g_saulKadaRuinsBArea0RuinsDSideRespawners, 3);
            state->step++;
            return;
        }
        SpawnStageEntities(g_saulKadaRuinsBArea0Area1SideRespawners, 3);
        state->step++;
    }
}

/* 0x800E7BF4 */
void UpdateSaulKadaRuinsB_Area4(StageEventState *state)
{
    int c1;
    int c2;
    uint16_t spawnSetting;
    uint32_t mapPieceLife;
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_AREA4_BLOCK_DESTROYED)) {
                mapPieceLife = GetMapPieceLife(
                    g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute);
                if ((short)mapPieceLife < 0) {
                    SetMapPieceState(
                        g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
                    SetGameFlag(FLAG_SAUL_KADA_RUINS_B_AREA4_BLOCK_DESTROYED);
                    state->step++;
                } else {
                    c1 = g_saulKadaRuinsBArea4Spreads[NEXT_RANDOM2() & 3];
                    c2 = g_saulKadaRuinsBArea4Spreads[NEXT_RANDOM2() & 3];
                    if ((g_frameCounter & 1) != 0) {
                        spawnSetting = g_frameCounter & 2;
                        SpawnSaulKadaRuinsFlameSpray((uint16_t *)g_saulKadaRuinsBArea4UpperFlameSpot, c1, c2,
                                                     spawnSetting != 0);
                        spawnSetting = g_frameCounter & 2;
                        SpawnSaulKadaRuinsFlameSpray((uint16_t *)g_saulKadaRuinsBArea4LowerFlameSpot, c1, c2,
                                                     spawnSetting != 0);
                    }
                }
                if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_AREA4_ENTITIES_SPAWNED) &&
                    g_player.position.components.z.parts.units > 0) {
                    SpawnStageEntities(g_saulKadaRuinsBArea4Entities, 1);
                    SetGameFlag(FLAG_SAUL_KADA_RUINS_B_AREA4_ENTITIES_SPAWNED);
                }
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7A74 */
void UpdateSaulKadaRuinsB_Area1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaRuinsBArea1Entities, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7E78 */
void UpdateSaulKadaRuinsB_Area7(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaRuinsBArea7Entities, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800F9DC4 */
void SaulKadaRuinsB_StartGroup0(SmallEntity *trigger)
{
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) ||
        !IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED)) {
        if (!trigger->step) {
            SpawnTriggerGroup(0);
            trigger->step = 1;
        }
    }
}

/* 0x800F9D1C */
void InitializeSaulKadaRuinsBGroupTrigger(SmallEntity *trigger)
{
    ZeroWordRange(&trigger->data, &trigger->data.words[1]);
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_CENTRAL_DOORS_UNLOCKED))
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 1;
    else
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 0;
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
        trigger->state = 1;
    else
        trigger->state = 2;
    trigger->step = 0;
    trigger->phase = 0;
    trigger->subPhase = 0;
}

/* 0x800F9F84 */
void SpawnTriggerGroup1Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(1);
        trigger->step = 1;
    }
}

extern SmallEntityFunc g_saulKadaRuinsBGroupTriggerStates[];

/* 0x800F9CE0 */
void UpdateSaulKadaRuinsBGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsBGroupTriggerStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsBSpawnerVariants[];

/* 0x800F9F08 */
void SaulKadaRuinsB_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsBSpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsBGroupTriggerVariants[];

/* 0x800F9D88 */
void RunSaulKadaRuinsBGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsBGroupTriggerVariants, variant)(self);
}
