#include "saul_kada_ruins_loading.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "saul_kada_ruins_abc.h"
#include "weapon.h"
#include "sound_names.h"
#include "main_resource_bits.h"
#include "saul_kada_ruins_map.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E75A8 */
void UpdateSaulKadaRuinsA_Area0(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_saulKadaRuinsAArea0MessageTrigger, 1);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ENTRY_SCENE_SEEN))
                state->step = 2;
            else
                state->step = 1;
            break;
        case 1:
            if (g_playerPosZ.parts.units > -1792) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_63);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_A_ENTRY_SCENE_SEEN);
                state->step = 2;
            }
            break;
        case 2:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 3;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E769C */
void UpdateSaulKadaRuinsA_Area1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_saulKadaRuinsAArea1MessageTrigger, 1);
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            state->step = 1;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E73FC */
void PrepareSaulKadaRuinsA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_gameplayState.location.bytes.area == 0) {
        SetGameFlag(FLAG_SAUL_KADA_RUINS_A_AREA0_VISITED);
    }
    if (g_gameplayState.location.bytes.area == 5) {
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_A_SMASHED) != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (68 - g_mapCellMinX)].attribute, 1);
        }
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_B_SMASHED) != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute, 1);
        }
    }
}

/* 0x800E78B0 in DAT/ST28T.BIN */
void CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7590 */
void CalincaRuinsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E763C */
void CalincaRuinsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E766C */
void CalincaRuinsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E795C */
void CalincaRuinsA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E73F0 */
void CalincaRuinsB_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7420 */
void CalincaRuinsB_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7634 */
void CalincaRuinsB_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7664 */
void CalincaRuinsB_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7700 */
void CalincaRuinsB_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7730 */
void CalincaRuinsB_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7760 */
void CalincaRuinsB_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7790 */
void CalincaRuinsB_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A98 */
void CalincaRuinsC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AC8 */
void CalincaRuinsC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AF8 */
void CalincaRuinsC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74A0 */
void UpdateDefenseAreaB_Area0(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75B4 */
void UpdateDefenseAreaB_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75E4 */
void UpdateDefenseAreaB_Area3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7704 */
void UpdateDefenseAreaB_Area5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78CC */
void UpdateDefenseAreaB_Area9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79B8 */
void UpdateDefenseAreaB_Area11(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79E8 */
void UpdateDefenseAreaB_Area12(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A18 */
void UpdateDefenseAreaB_Area13(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7B48 */
void UpdateDefenseAreaB_Area15(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7314 */
void FlutterC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7344 */
void FlutterC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7374 */
void FlutterC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A78 */
void MandaRuins_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7EC4 */
void MandaRuinsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7EF4 */
void MandaRuinsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AA8 */
void MandaRuins_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AD8 */
void MandaRuins_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7AFC */
void MandaRuinsB_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7BD0 */
void MandaRuinsB_CheckEventSceneRequest9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C00 */
void MandaRuinsB_CheckEventSceneRequest10(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C30 */
void MandaRuinsB_CheckEventSceneRequest11(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7C60 */
void MandaRuinsB_CheckEventSceneRequest12(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7E94 */
void MandaRuinsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7DCC */
void MandaRuinsB_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7DFC */
void MandaRuinsB_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7E2C */
void MandaRuinsB_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F00 */
void MandaRuinsB_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F30 */
void MandaRuinsB_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F60 */
void MandaRuinsB_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F90 */
void MandaRuinsB_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7534 */
void MotherZoneA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E760C */
void MotherZoneA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E763C */
void MotherZoneA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7710 */
void CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7830 */
void CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78DC */
void CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E790C */
void CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E793C */
void DefenseAreaA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E796C */
void DefenseAreaA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A58 */
void DefenseAreaA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A88 */
void DefenseAreaA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74B0 */
void MotherZoneC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E757C */
void MotherZoneC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75AC */
void MotherZoneC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75DC */
void MotherZoneC_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E760C */
void MotherZoneC_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7560 */
void MotherZoneD_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7590 */
void MotherZoneD_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75C0 */
void MotherZoneD_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E73F4 */
void MotherZoneE_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74CC */
void MotherZoneE_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74FC */
void MotherZoneE_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E752C */
void MotherZoneE_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7558 */
void PokteCavernsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7588 */
void PokteCavernsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75B8 */
void PokteCavernsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75E8 */
void PokteCavernsA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E76BC */
void PokteCavernsA_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E76EC */
void PokteCavernsA_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E771C */
void PokteCavernsA_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E774C */
void PokteCavernsA_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E777C */
void PokteCavernsA_CheckEventSceneRequest9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7734 */
void SaulKadaRuins_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78A4 */
void SaulKadaRuins_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78D4 */
void SaulKadaRuins_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E77A0 */
void SaulKadaRuinsE_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E77D0 */
void SaulKadaRuinsE_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7764 */
void UpdateSaulKadaRuinsA_Area3_Story13(StageEventState *state)
{
    switch (state->step) {
        case 2:
            break;
        case 0:
            SetGameFlag(FLAG_DOOR_LOCKED(9));
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) ||
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(9));
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 2;
                break;
            }
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_1_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_2_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_3_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_4_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_5_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_6_DEFEATED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(9));
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED);
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E71B4 */
void SetupSaulKadaRuinsA(void)
{
    g_actorTypes = g_saulKadaRuinsAActorTypes;
    g_modelTypes = g_saulKadaRuinsAModelTypes;
    g_objectTypes = g_saulKadaRuinsAObjectTypes;
    g_unitTypes = g_saulKadaRuinsAUnitTypes;
    g_smallTypes = g_saulKadaRuinsASmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsASpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_saulKadaRuinsAreaSignals;
    g_stagePaletteFades = g_saulKadaRuinsAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_saulKadaRuinsAEventScenes;
    g_stageVoiceClips = g_saulKadaRuinsVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaRuinsVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 1);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

/* 0x800E7520 */
void UpdateSaulKadaRuinsD(void)
{
    g_saulKadaRuinsDStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsA(void)
{
    g_saulKadaRuinsAStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsB(void)
{
    g_saulKadaRuinsBStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsC(void)
{
    g_saulKadaRuinsCStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsE(void)
{
    g_saulKadaRuinsEStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

/* 0x800E7904 */
void UpdateSaulKadaRuinsA_Area6(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
            SpawnStageEntities(g_saulKadaRuinsAArea6TalkingNpc, 1);
        state->step = 1;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79C4 */
void UpdateSaulKadaRuinsA_Area2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
}

/* 0x800E7A0C */
void UpdateSaulKadaRuinsA_Area3_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(9));
        state->step++;
    }
}

/* 0x800E72CC */
void EnterSaulKadaRuinsA_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsAMapTileTextures, g_saulKadaRuinsAFogLevels,
                        &g_saulKadaRuinsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSaulKadaRuinsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_saulKadaRuinsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
