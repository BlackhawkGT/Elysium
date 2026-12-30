#include "angles.h"
#include "animation_pose_build.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "compact_scene_work.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_resource_slots.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "random.h"
#include "saul_kada_ruins_abc.h"
#include "saul_kada_ruins_loading.h"
#include "saul_kada_ruins_map.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "scene_resource_allocators.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E7944 */
void UpdateSaulKadaRuinsC_Area3(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_C_AREA3_SCENE_SEEN) == 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_44);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_C_AREA3_SCENE_SEEN);
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                state->step = 1;
                return;
            }
            if (IsGameFlagSet(FLAG_HOVER_GUSTAFF_DEFEAT_SCENE_SEEN) == 0) {
                SpawnStageEntities(g_saulKadaRuinsCArea3DrillBon, 1);
                state->step = 1;
            } else {
                state->step = 2;
                break;
            }
            /* fall through */
        case 1:
            if (IsGameFlagSet(FLAG_HOVER_GUSTAFF_DEFEATED) != 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_45);
                SetGameFlag(FLAG_HOVER_GUSTAFF_DEFEAT_SCENE_SEEN);
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                ClearGameFlag(FLAG_DOOR_LOCKED(7));
                state->step = 2;
                return;
            }
            break;
        default:
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7C0C */
void UpdateSaulKadaRuinsC_Area0_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(7));
        ClearGameFlag(FLAG_DOOR_LOCKED(8));
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        ClearGameFlag(FLAG_DOOR_LOCKED(5));
        state->step++;
    }
}

/* 0x800E7A4C */
void UpdateSaulKadaRuinsC_Area4(StageEventState *state)
{
    if (!IsGameFlagSet(0x591)) {
        if (state->step == 0) {
            if (g_playerPosZ.parts.units > 0) {
                SpawnStageEntities(g_saulKadaRuinsCArea4MessageTrigger, 1);
                state->step = 1;
            }
        } else if (g_playerPosZ.parts.units <= 0) {
            state->entities[1].header->state = 2;
            state->step = 0;
        }
    }
    if (state->subStep == 0) {
        if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_C_AREA5_SCENE_SEEN)) {
            SpawnStageEntities(g_saulKadaRuinsCArea4BalKaccheAreaTrigger, 1);
        }
        state->subStep = 1;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7B24 */
void UpdateSaulKadaRuinsC_Area5(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_C_AREA5_SCENE_SEEN)) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_42);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_C_AREA5_SCENE_SEEN);
                SetGameFlag(FLAG_DOOR_LOCKED(7));
                SetGameFlag(FLAG_DOOR_LOCKED(8));
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                state->step = 1;
                return;
            }
            state->step = 2;
            break;
        case 1:
            if (g_dialogueEvent.active == 0) {
                if (IsGameFlagSet(FLAG_HOVER_GUSTAFF_DEFEATED)) {
                    StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_43);
                    ClearGameFlag(FLAG_DOOR_LOCKED(8));
                    state->step = 2;
                    return;
                }
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E759C */
void UpdateSaulKadaRuinsC_Area0_Story13(StageEventState *state)
{
    Actor *drillBon;
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND) != 0) {
                SpawnStageEntities(g_saulKadaRuinsCArea0Spawner, 1);
                state->step = 5;
                break;
            }
            if (IsGameFlagSet(FLAG_HOVER_GUSTAFF_DEFEAT_SCENE_SEEN) != 0) {
                SetSpawnerKindsEnabled(2, 0);
            } else {
                SpawnStageEntities(g_saulKadaRuinsCArea0Spawner, 1);
            }
            if (IsGameFlagSet(FLAG_HOVER_GUSTAFF_DEFEAT_SCENE_SEEN) != 0 &&
                IsGameFlagSet(FLAG_DRILL_BON_FIGHT_OVER) == 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
                SetGameFlag(FLAG_DOOR_LOCKED(8));
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                SetGameFlag(FLAG_DOOR_LOCKED(5));
                SpawnStageEntities(g_saulKadaRuinsCArea0DrillBon, 1);
                state->step = 1;
                break;
            }
            state->step = 4;
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0 &&
                PlayMissionStart(state, MESSAGE_SAUL_KADA_RUINS_C_GET_KEY_BACK_MISSION) != 0) {
                SetStageAudioParameters(MUSIC_SAUL_KADA_CHASE, 0x380, 2, 1);
                state->step = 2;
                state->subStep = 0;
            }
            break;
        case 2:
            if (g_dialogueEvent.active != 0)
                break;
            if (IsGameFlagSet(FLAG_DRILL_BON_DEFEATED) != 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_46);
                state->step = 4;
                break;
            }
            if (IsGameFlagSet(FLAG_DRILL_BON_REACHED_GOAL) != 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_47);
                state->step = 3;
            } else {
                drillBon = state->entities[0].actor;
                if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_C_MESSAGE_1F_SHOWN) == 0 &&
                    drillBon->life < *(short *)&drillBon->maxLife / 2 && GetMessageBoxStatus(2) == 0) {
                    OpenMessageBox(2, DIALOGUE_TEXT_TABLE, 0x1f);
                    SetGameFlag(FLAG_SAUL_KADA_RUINS_C_MESSAGE_1F_SHOWN);
                }
                if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_C_MESSAGE_1E_SHOWN) == 0 &&
                    drillBon->headPitchData.roamPoint != 0 && GetMessageBoxStatus(2) == 0) {
                    OpenMessageBox(2, DIALOGUE_TEXT_TABLE, 0x1e);
                    SetGameFlag(FLAG_SAUL_KADA_RUINS_C_MESSAGE_1E_SHOWN);
                }
            }
            break;
        case 3:
            if (PlayMissionStart(state, MESSAGE_SAUL_KADA_RUINS_C_LAVA_KEY_MISSION) != 0) {
                state->step = 4;
                state->subStep = 0;
            }
            break;
        case 4:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND) == 0 || g_dialogueEvent.active != 0)
                break;
            ResetMessageBox(4, 1);
            BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_SAUL_KADA_RUINS_C_THIRD_KEY_FOUND_WARP);
            SetGameFlag(ITEM_FLAG_BASE + ITEM_THIRD_KEY);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            SetGameFlag(FLAG_RESET_PLAYER_AFTER_SCENE);
            ClearGameFlag(FLAG_DOOR_LOCKED(8));
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            ClearGameFlag(FLAG_DOOR_LOCKED(1));
            ClearGameFlag(FLAG_DOOR_LOCKED(5));
            state->step = 5;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E74C8 */
void PrepareSaulKadaRuinsC_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
    if (g_currentArea != 0)
        SetSpawnerKindsEnabled(2, 0);
}

/* 0x800E7258 */
void SetupSaulKadaRuinsC(void)
{
    g_actorTypes = g_saulKadaRuinsCActorTypes;
    g_modelTypes = g_saulKadaRuinsCModelTypes;
    g_objectTypes = g_saulKadaRuinsCObjectTypes;
    g_unitTypes = g_saulKadaRuinsCUnitTypes;
    g_smallTypes = g_saulKadaRuinsCSmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsCSpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsCSpawnGroups;
    g_stageEncounters = &g_saulKadaRuinsCEncounters;
    g_areaSignals = g_saulKadaRuinsCAreaSignals;
    g_stagePaletteFades = g_saulKadaRuinsCPaletteFades;
    g_cellZones = g_saulKadaRuinsCCellZones;
    ResetSpawners(0x17);
    g_stageEventScenes = g_saulKadaRuinsCEventScenes;
    g_stageVoiceClips = g_saulKadaRuinsCVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaRuinsCVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 3);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

/* 0x800E7380 */
void EnterSaulKadaRuinsC_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsCMapTileTextures,
                        g_currentArea == 0 ? g_saulKadaRuinsCArea0FogLevels : g_saulKadaRuinsCFogLevels,
                        &g_saulKadaRuinsCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSaulKadaRuinsC_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_saulKadaRuinsCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x80100688 */
void AdvanceToStateOne(SmallEntity *self)
{
    self->state = 1;
    self->step = 0;
}

/* clang-format off */
/* 0x801065B4 */
EntitySpawn g_saulKadaRuinsCArea0DrillBon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x48, 0, 0, 0, { 0, 0, 0, 0 }, -5120, -64, 4864, 0 },
};
/* clang-format on */

/* 0x80100698 */
void SaulKadaRuinsC_SpawnFlameJetPair(SmallEntity *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Model *model;
    int i;
    PaddedShortVector spots[2] = {
        { 48, -1040, 2224, 0 },
        { 976, -1040, 2224, 0 },
    };
    if ((g_frameCounter & 0x10) != 0) {
        if ((g_frameCounter & 3) == 0) {
            for (i = 0; i < 2; i++) {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE;
                    model->type = 0x44;
                    model->variant = 0;
                    model->position.components.x.parts.units = spots[i].x;
                    model->position.components.y.parts.units = spots[i].y;
                    model->position.components.z.parts.units = spots[i].z;
                    model->rotation.pitch = ANGLE_270;
                    model->rotation.heading = 0;
                    model->rotation.roll = 0;
                    model->spawn.values.spawnValue = 8;
                }
            }
        }
    }
}

/* 0x8010088C */
void SaulKadaRuinsC_PickSpotAwayFromPlayer(SmallEntity *spawner)
{
    KeyModelSpawnerWork *work = KEY_MODEL_SPAWNER_WORK(spawner);
    RecoveredShortVector3 playerPoint;
    uint8_t spot;
    signed char pick;
    if (work->model->step == 4) {
        pick = NEXT_RANDOM2() & 7;
        spot = g_saulKadaRuinsCSpotOrder[pick];
        playerPoint.x = g_playerEntity.position.components.x.parts.units;
        playerPoint.y = g_playerEntity.position.components.y.parts.units;
        playerPoint.z = g_playerEntity.position.components.z.parts.units;
        if (GetDistanceXZShort(&g_saulKadaRuinsCSpots[spot].x, &playerPoint.x) < 1536) {
            if (pick == 7) {
                spot = g_saulKadaRuinsCSpotOrder[0];
            } else {
                spot = g_saulKadaRuinsCSpotOrder[pick + 1];
            }
        }
        if (work->lastSpot == spot) {
            if (pick == 7) {
                spot = g_saulKadaRuinsCSpotOrder[0];
            } else {
                spot = g_saulKadaRuinsCSpotOrder[pick + 1];
            }
        }
        work->lastSpot = spot;
        work->model->position.components.x.value = g_saulKadaRuinsCSpots[spot].x * 65536;
        work->model->position.components.y.value = g_saulKadaRuinsCSpots[spot].y * 65536;
        work->model->position.components.z.value = g_saulKadaRuinsCSpots[spot].z * 65536;
        work->model->step = 2;
    }
}

/* 0x800F0F78 */
void KimotomaC_ExplodeWhenPieceBroken(SmallEntity *spawner)
{
    unsigned cellIndex;
    switch (spawner->step) {
        case 0:
            cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 72;
            cellIndex -= g_mapCellMinX;
            if ((short)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0) {
                SetGameFlag(0x58A);
                SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot1);
                SpawnTriggerGroup(1);
                ++spawner->step;
            }
            break;
        case 1:
            SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot2);
            ++spawner->step;
            return;
        case 2:
            SpawnExplosionAtShortPosition(g_kimotomaCExplosionSpot3);
            RemoveSmallEntity(spawner);
            return;
    }
}

/* 0x80100800 */
void SaulKadaRuinsC_SpawnMotherZoneKey(SmallEntity *self)
{
    Model *model;
    ++self->state;
    *(volatile uint8_t *)&KEY_MODEL_SPAWNER_WORK(self)->lastSpot = 255;
    model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->type = 0x40;
        model->subtype = 3;
        model->variant = 0;
        model->statsRow = 0;
        model->rotation.roll = 0;
        model->rotation.pitch = 0;
        model->rotation.heading = 0;
        model->spawn.settings.spawnSetting = 1;
        model->position.components.x.value = 0xef000000;
        model->position.components.y.value = 0x00800000;
        model->position.components.z.value = 0x11000000;
        KEY_MODEL_SPAWNER_WORK(self)->model = (EntityBody *)model;
    }
}

extern SmallEntityFunc g_saulKadaRuinsCGroupTriggerStates[];

/* 0x800FF878 */
void UpdateSaulKadaRuinsCGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsCGroupTriggerStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsCGroupTriggerVariants[];

/* 0x800FF8E8 */
void RunSaulKadaRuinsCGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsCGroupTriggerVariants, variant)(self);
}

/* 0x800F41C4 */
/* Each spot is x, y, z and the explosion's spawn value. */
int16_t g_kimotomaCExplosionSpot1[4] = {
    4000,
    -128,
    576,
    384,
};

/* 0x800F41CC */
int16_t g_kimotomaCExplosionSpot2[4] = {
    3952,
    -96,
    256,
    128,
};

/* 0x800F41D4 */
int16_t g_kimotomaCExplosionSpot3[4] = {
    3920,
    -144,
    1040,
    224,
};
