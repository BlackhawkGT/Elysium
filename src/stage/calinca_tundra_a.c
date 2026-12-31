#include "angles.h"
#include "area_camera.h"
#include "area_spawn_scripts.h"
#include "area_transition.h"
#include "audio_state.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "encounters.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "main_resource_slots.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon.h"
#include "world_functions.h"

extern SmallEntityFunc g_calincaTundraASpawnerStates[];

extern MapTileTextures g_calincaTundraAMapTileTextures;
extern uint32_t g_calincaTundraAAreaFogLevels[];
extern MapRenderSettings g_calincaTundraAAreaDrawSettings[];
extern BackgroundLayerSettings **g_calincaTundraABackgroundLayers[];
extern uint32_t *g_calincaTundraABackdrops[];
extern EntitySpawn *g_calincaTundraAAreaEntities[];
extern AreaCamera g_calincaTundraAAreaCameras[];
extern AreaDoor *g_calincaTundraAAreaDoors[];

/* 0x800E7074 */
void SetupCalincaTundraA(void)
{
    g_actorTypes = g_calincaTundraAActorTypes;
    g_modelTypes = g_calincaTundraAModelTypes;
    g_objectTypes = g_calincaTundraAObjectTypes;
    g_unitTypes = g_calincaTundraAUnitTypes;
    g_smallTypes = g_calincaTundraASmallTypes;
    g_stageSpawnTriggers = 0;
    g_stageSpawnGroups = 0;
    g_stageEncounters = &g_calincaTundraAEncounters;
    g_areaSignals = g_calincaTundraAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x12);
    g_stageWalkRoutes = g_calincaTundraAWalkRoutes;
    g_stageEventScenes = g_calincaTundraAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_CALINCA_TUNDRA, AUDIO_HAS_BATTLE_MUSIC | MUSIC_CALINCA_TUNDRA_BATTLE << 8);
    g_minimapDrawer = DrawMinimapCalinca;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800EE9E0 */
void UpdateCalincaTundraASpawner(SmallEntity *self)
{
    g_calincaTundraASpawnerStates[self->state](self);
}

/* 0x800E717C */
void EnterCalincaTundraA_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaTundraAMapTileTextures, g_calincaTundraAAreaFogLevels,
                        &g_calincaTundraAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaTundraABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaTundraABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaTundraAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaTundraAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_calincaTundraAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800EECD0 */
void SwitchEncountersByPlayerX(SmallEntity *spawner)
{
    Actor *actor;
    int i;
    switch (spawner->phase) {
        case 0:
            if (g_playerEntity.position.components.x.parts.units > -3584) {
                g_stageEncounters->picks = g_calincaTundraAEncounterPicks;
                SetGameFlag(0x680);
            } else {
                g_stageEncounters->picks = g_calincaTundraAEncounterPicks;
                ClearGameFlag(0x680);
            }
            if (g_playerEntity.position.components.x.parts.units < -4608) {
                ClearGameFlag(0x683);
                spawner->phase = 1;
            } else if (g_playerEntity.position.components.x.parts.units > -2048) {
                SetSpawnerKindsEnabled(2, 1);
                ClearGameFlag(0x683);
                spawner->phase = 1;
            }
            break;
        case 1:
            if (g_playerEntity.position.components.x.parts.units < -2048 &&
                g_playerEntity.position.components.x.parts.units > -4608) {
                SetSpawnerKindsEnabled(2, 0);
                SetGameFlag(0x683);
                spawner->phase = 0;
            }
            break;
    }
    ClearGameFlag(FLAG_CALINCA_TUNDRA_A_ENEMIES_PRESENT);
    i = 0;
    while (i < 32) {
        i++;
        actor = &g_actors[i];
        /* Roll (0x60) and the snow rabbits (0x7e) don't count as enemies. */
        if ((actor->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) != 0 && actor->type != 0x60 && actor->type != 0x7e &&
            actor->type != 0) {
            SetGameFlag(FLAG_CALINCA_TUNDRA_A_ENEMIES_PRESENT);
            if (IsGameFlagSet(0x680) != 0) {
                SetGameFlag(FLAG_CALINCA_TUNDRA_A_ROLL_SCARED);
            }
            return;
        }
    }
}

/* 0x800E73A8 */
void UpdateCalincaTundraA_Area0_Story15(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0Story15Entities, 1);
        state->step++;
    }
}

/* 0x800E73FC */
void UpdateCalincaTundraA_Area0_Story16(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0Story15Entities, 2);
        state->step++;
    }
}

/* 0x800E7450 */
void UpdateCalincaTundraA_Area0_Story17To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0LateEntities, 1);
        state->step++;
    }
}

/* 0x800E7448 */
void CalincaTundraA_DoNothing(StageEventState *state)
{
}

/* 0x800EEA1C */
void SpawnRollInCalincaTundra(SmallEntity *spawner)
{
    Actor *roll;
    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    if (g_storyProgress != 0 || IsGameFlagSet(0x5e2) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
    } else if (IsGameFlagSet(0x5e1) != 0) {
        int cellIndex = g_mapCellCountX * (59 - g_mapCellMinZ) + 89;
        SetMapPieceState(g_mapCells[cellIndex - g_mapCellMinX].attribute, 1);
        SpawnAndPlaceActor(&g_calincaRollSettings, &g_calincaRollSettings.x, &roll);
        if (g_player.position.components.x.parts.units == 13824 &&
            g_player.position.components.z.parts.units == -4864) {
            if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART) != 0) {
                NEXT_RANDOM2();
                switch (g_randomSeed & 3) {
                    case 0:
                        roll->position.components.x.parts.units = -512;
                        roll->position.components.z.parts.units = -3328;
                        roll->rotation.heading = 3328;
                        break;
                    case 1:
                        roll->position.components.x.parts.units = 5735;
                        roll->position.components.z.parts.units = -4867;
                        roll->rotation.heading = 1328;
                        break;
                    case 2:
                        roll->position.components.x.parts.units = 6912;
                        roll->position.components.z.parts.units = -1792;
                        roll->rotation.heading = 0;
                        break;
                    case 3:
                        roll->position.components.x.parts.units = -7680;
                        roll->position.components.z.parts.units = -6912;
                        roll->rotation.heading = ANGLE_225;
                        break;
                }
            } else {
                roll->position.components.x.parts.units = 13680;
                roll->position.components.z.parts.units = -4864;
                roll->rotation.heading = ANGLE_270;
                BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_CALINCA_TUNDRA_A_LETS_HURRY);
            }
        } else if (g_player.position.components.x.parts.units == 12288 &&
                   g_player.position.components.z.parts.units == -2304) {
            roll->position.components.x.parts.units = 12160;
            roll->position.components.z.parts.units = -2304;
            roll->rotation.heading = ANGLE_270;
        }
    }
    ENTITY_START_STATE(spawner, 1);
    SetSpawnerKindsEnabled(2, 0);
    SwitchEncountersByPlayerX(spawner);
}
