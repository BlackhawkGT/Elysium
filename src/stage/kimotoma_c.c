#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_c.h"
#include "kimotoma_stage_loading.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_resource_allocators.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E7574 */
void UpdateKimotomaC_Area0(StageEventState *state)
{
    if (state->step == 0) {
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E79C8 */
void UpdateKimotomaC_Area2_Story12(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        SetGameFlag(0x5CC);
        state->step++;
    }
}

/* 0x800E7A2C */
void UpdateKimotomaC_Area3_Story12(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        SetGameFlag(0x5CC);
        state->step++;
    }
}

/* 0x800E75CC */
void UpdateKimotomaC_Area1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SpawnStageEntities(&g_kimotomaCArea1Spawns.spawner, 1);
            if (IsGameFlagSet(FLAG_KIMOTOMA_HOSTAGE_FREED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_MATRIX_BATTERY_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_CANNON_1_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_CANNON_1_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_CANNON_2_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_CANNON_2_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_CANNON_3_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_CANNON_3_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_PROP_1_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_PROP_1_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_PROP_2_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_PROP_2_DESTROYED);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_PROP_3_DESTROYED) != 0) {
                SetStageFlag(STAGE_FLAG_KIMOTOMA_C_PROP_3_DESTROYED);
            }
            SpawnCountingGroup(0);
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_AREA1_ENEMIES_DEFEATED) == 0) {
                RestoreAudioChannelLevels(4, 546, 0);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_DOOR_1_UNLOCKED) == 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                if (IsGameFlagSet(FLAG_KIMOTOMA_HOSTAGE_FREED) != 0) {
                    SpawnStageEntities(&g_kimotomaCArea1Spawns.itemPickup, 1);
                    SpawnStageEntities(&g_kimotomaCArea1Spawns.messageTrigger, 1);
                }
            } else {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_HOSTAGE_FREED) == 0) {
                SpawnStageEntities(g_kimotomaCArea1Spawns.hostage, 2);
            }
            if (IsGameFlagSet(0x58A) != 0) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (72 - g_mapCellMinX)].attribute,
                                 1);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (72 - g_mapCellMinX)].attribute,
                                 1);
                SpawnTriggerGroup(2);
            }
            if (IsGameFlagSet(FLAG_KIMOTOMA_C_AREA1_TALK_DONE) != 0) {
                state->step = 2;
                break;
            }
            SetGameFlag(FLAG_KIMOTOMA_C_AREA1_TALK_DONE);
            state->step++;
        case 1:
            if (Kimotoma_PlayDialogue(state) != 0) {
                state->step++;
            }
            break;
        case 2:
            if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_MATRIX_BATTERY_DESTROYED) != 0) {
                SetGameFlag(0x5CC);
            }
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_BLUE_BONNE_KEY) != 0) {
                SetGameFlag(FLAG_KIMOTOMA_C_DOOR_1_UNLOCKED);
                SetGameFlag(0x5CD);
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_C_AREA1_ENEMIES_DEFEATED) == 0) {
        if (GetCountingGroupAlive() == 0) {
            SetGameFlag(FLAG_KIMOTOMA_C_AREA1_ENEMIES_DEFEATED);
            FadeAudioChannelsToLevel(4, 273, 0, 0);
        }
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_MATRIX_BATTERY_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_HOSTAGE_FREED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_CANNON_1_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_CANNON_1_DESTROYED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_CANNON_2_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_CANNON_2_DESTROYED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_CANNON_3_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_CANNON_3_DESTROYED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_PROP_1_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_PROP_1_DESTROYED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_PROP_2_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_PROP_2_DESTROYED);
    }
    if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_PROP_3_DESTROYED) != 0) {
        SetGameFlag(FLAG_KIMOTOMA_C_PROP_3_DESTROYED);
    }
}

/* 0x800E7210 */
void SetupKimotomaC(void)
{
    int mode;
    g_actorTypes = g_kimotomaCActorTypes;
    g_modelTypes = g_kimotomaCModelTypes;
    g_objectTypes = g_kimotomaCObjectTypes;
    g_unitTypes = g_kimotomaCUnitTypes;
    g_smallTypes = g_kimotomaCSmallTypes;
    g_stageSpawnTriggers = g_kimotomaCSpawnTriggers;
    g_stageSpawnGroups = g_kimotomaCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_kimotomaCEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_kimotomaCVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    if (g_currentArea == 1) {
        if (IsGameFlagSet(FLAG_KIMOTOMA_C_AREA1_ENEMIES_DEFEATED) == 0)
            mode = 1;
        else
            mode = 2;
    } else
        mode = 0;
    SetStageAudioParameters(MUSIC_KIMOTOMA_CRISIS, 0xFE, 2, mode);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E7340 */
void EnterKimotomaC_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaCMapTileTextures, g_kimotomaCFogLevels,
                        &g_kimotomaCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaCAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.location.bytes.area < 2u) {
        SelectSpecialWeaponMode(1);
        g_minimapDrawer = DrawMinimapOutdoor;
    } else {
        SelectSpecialWeaponMode(0);
        g_minimapDrawer = 0;
    }
}

/* 0x800F0ECC */
void KimotomaC_InitSpawner(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    switch (spawner->variant) {
        case 0:
            ENTITY_START_STATE(spawner, 1);
            return;
        case 1:
            if (IsGameFlagSet(0x58A)) {
                RemoveSmallEntity(spawner);
                return;
            }
            break;
    }
    ENTITY_START_STATE(spawner, 1);
}

extern SmallEntityFunc g_kimotomaCSpawnerStates[];

/* 0x800F0E90 */
void UpdateKimotomaCSpawner(SmallEntity *self)
{
    g_kimotomaCSpawnerStates[self->state](self);
}

extern SmallEntityFunc g_kimotomaCSpawnerVariants[];

/* 0x800F0F34 */
void KimotomaC_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaCSpawnerVariants, variant)(self);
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
