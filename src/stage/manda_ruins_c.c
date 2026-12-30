#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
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
#include "main_functions.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"

extern SmallEntityFunc g_mandaRuinsCSpawnerStates[];

extern SmallEntityFunc g_mandaRuinsCSpawnerVariants[];

/* 0x800FF938 */
void MandaRuinsCSpawner_Init(SmallEntity *self)
{
#if MML2_REGION_US
    Unit *unit;
#endif
    ZeroWordRange(&self->data, &self->data.words[1]);
    ClearStageFlag(STAGE_FLAG_MANDA_RUINS_C_JAKKO_1_DEFEATED);
    ClearStageFlag(STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED);
    SpawnCountingGroup(1);
    SMALL_SPAWNER_DATA(self)->extra.actors.actorA = 2;
#if MML2_REGION_US
    if (self->variant == 0) {
        if (g_storyProgress >= 5) {
            SetGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
        } else {
            ClearGameFlag(FLAG_ELECTRIC_FLOORS_OFF);
            unit = CreateCommonUnit();
            if (unit != 0) {
                unit->flags = 1;
                unit->type = 2;
                unit->variant = 0;
                unit->spawn.settings.spawnSetting = 4;
                unit->spawnFlags |= 2;
            }
        }
    }
#endif
    ENTITY_START_STATE(self, 1);
}

/* 0x800E79FC */
void UpdateMandaRuinsC_Area2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        RestoreAudioChannelLevels(4, 163, 0);
        state->step++;
    }
}

/* 0x800E7A54 */
void UpdateMandaRuinsC_Area3(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 163, 0, 0);
        if (!IsGameFlagSet(FLAG_GALGALFUMMI_DEFEATED))
            SpawnStageEntities(g_mandaRuinsCArea3Npc, 1);
        state->step++;
    }
}

/* 0x800E7ACC */
void UpdateMandaRuinsC_Area4(StageEventState *state)
{
    Player *player = &g_player;
    switch (state->step) {
        case 0:
            state->step = IsGameFlagSet(FLAG_MANDA_RUINS_C_SCENE_1A_SEEN) ? 5 : 1;
            return;
        case 1:
            if (player->position.components.x.parts.units >= 2688 &&
                player->position.components.z.parts.units >= -128 && player->position.components.z.parts.units <= 128) {
                SetGameFlag(FLAG_MANDA_RUINS_C_SCENE_1A_SEEN);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                StartEventScene(EVENT_SCENE_MANDA_RUINS_1A);
                state->step = 2;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_GALGALFUMMI_DEFEATED) != 0) {
                StartEventScene(EVENT_SCENE_MANDA_RUINS_0E);
                state->step = 3;
                return;
            }
            break;
        case 3:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_KEY) != 0 && g_dialogueEvent.active == 0) {
                BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_MANDA_RUINS_C_FIRST_KEY_FOUND);
                state->step++;
                return;
            }
            break;
        case 4:
            if (g_dialogueEvent.active == 0) {
                BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_MANDA_RUINS_C_WARP_TO_POKTE_PLAINS);
                state->step++;
            }
    }
}

/* 0x800E7670 */
void SetupMandaRuinsC(void)
{
    g_actorTypes = g_mandaRuinsCActorTypes;
    g_modelTypes = g_mandaRuinsCModelTypes;
    g_objectTypes = g_mandaRuinsCObjectTypes;
    g_unitTypes = g_mandaRuinsCUnitTypes;
    g_smallTypes = g_mandaRuinsCSmallTypes;
    g_stageSpawnTriggers = g_mandaRuinsCSpawnTriggers;
    g_stageSpawnGroups = g_mandaRuinsCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_mandaRuinsCAreaSignals;
    g_stagePaletteFades = g_mandaRuinsCPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_mandaRuinsCEventScenes;
    g_stageVoiceClips = g_mandaRuinsCVoiceClips;
    g_stageVoiceClipsHigh = g_mandaRuinsCVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 1);
    SetStageAudioParameters(MUSIC_MANDA_RUINS, 0x1E, 2, 1);
    g_stageMapDrawer = DrawMapMandaRuins;
    g_minimapDrawer = DrawMinimapMandaRuins;
}

/* 0x800FF9C8 */
void MandaRuinsCSpawner_SpawnJakkosOnFlags(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    if (IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_C_JAKKO_1_DEFEATED)) {
        NEXT_RANDOM2();
        SpawnCountedJakkoKind6(&g_mandaRuinsCJakko1Spots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_C_JAKKO_1_DEFEATED);
        if (--data->extra.actors.actorA == 0) {
            RemoveSmallEntity(self);
            return;
        }
    }
    if (IsStageFlagSet(STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED)) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) == 3 && FixingOriginalBugs()) { /* bug fix */
            SpawnCountedJakkoKind6(&g_mandaRuinsCJakko2Spots[(g_randomSeed >> 2) % 3],
                                   STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED);
        } else if ((g_randomSeed & 3) == 3) {
            static SpawnSpot spotPastList = {-1236, 0, -664, 0};
            SpawnCountedJakkoKind6(&spotPastList, STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED);
        } else /* end of bug fix */
        SpawnCountedJakkoKind6(&g_mandaRuinsCJakko2Spots[g_randomSeed & 3], STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED);
        if (--data->extra.actors.actorA == 0) {
            RemoveSmallEntity(self);
        }
    }
}

/* 0x800FF8FC */
void UpdateMandaRuinsCSpawner(SmallEntity *self)
{
    g_mandaRuinsCSpawnerStates[self->state](self);
}

/* 0x800FF98C */
void MandaRuinsCSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_mandaRuinsCSpawnerVariants, variant)(self);
}

/* 0x800E779C */
void EnterMandaRuinsC_Area(int mode)
{
    LoadMapRenderHeader(&g_mandaRuinsCMapTileTextures, g_mandaRuinsCFogLevels,
                        &g_mandaRuinsCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_mandaRuinsCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_mandaRuinsCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_mandaRuinsCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_mandaRuinsCAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_mandaRuinsCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7C1C */
void MandaRuinsC_UnlockAllDoors(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7C64 */
void MandaRuinsC_UnlockAllDoors2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7CAC */
void MandaRuinsC_UnlockAllDoors3(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7CF4 */
void MandaRuinsC_UnlockAllDoors4(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7D3C */
void MandaRuinsC_UnlockAllDoors5(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E796C */
void MandaRuinsC_UnlockAllDoors6(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E79B4 */
void MandaRuinsC_UnlockAllDoors7(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}
