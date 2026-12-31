#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "encounters.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "yosyonke_a.h"
#include "yosyonke_a_spawns.h"

/* 0x800E72DC */
void SetupYosyonkeA(void)
{
    g_actorTypes = g_yosyonkeAActorTypes;
    g_modelTypes = g_yosyonkeAModelTypes;
    g_objectTypes = g_yosyonkeAObjectTypes;
    g_unitTypes = g_yosyonkeAUnitTypes;
    g_smallTypes = g_yosyonkeASmallTypes;
    g_stageSpawnTriggers = g_yosyonkeASpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_yosyonkeAWalkRoutes;
    g_stageEventScenes = g_yosyonkeAEventScenes;
    g_stageVoiceClips = g_yosyonkeAVoiceClips;
    g_stageVoiceClipsHigh = g_yosyonkeAVoiceClipsHigh;
    if (g_storyProgress == 0 && !IsGameFlagSet(FLAG_YOSYONKE_LANDING_PAD_SCENE_SEEN))
        SetupStageAudio(MUSIC_NONE, 0);
    else
        SetupStageAudio(MUSIC_YOSYONKE_CITY, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800E769C */
void UpdateYosyonkeA_LandingPad_Story0(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_YOSYONKE_LANDING_PAD_SCENE_SEEN)) {
            SpawnStageEntities(g_yosyonkeALandingPadEntities, 1);
            SetGameFlag(FLAG_YOSYONKE_LANDING_PAD_SCENE_SEEN);
            StartEventScene(EVENT_SCENE_CALINCA_55);
            return;
        }
        if (!IsGameFlagSet(FLAG_ROLL_AT_LANDING_PAD))
            SetGameFlag(FLAG_DOOR_LOCKED(1));
        SpawnStageEntities(g_yosyonkeALandingPadEntities, 5);
        state->step++;
    }
}

/* 0x800EEA74 */
void SpawnRollAtYosyonkeLandingPad(SmallEntity *self)
{
    Actor *roll;
    EntitySpawn *spawn;
    ZeroWordRange(&self->data, &self->data.words[1]);
    if (g_gameplayState.location.bytes.area == 0 && g_gameplayState.storyProgress == 0) {
        if (IsGameFlagSet(FLAG_ROLL_AT_LANDING_PAD)) {
            spawn = &g_landingPadRollSpawn;
            SpawnAndPlaceActor(spawn, &spawn->x, &roll);
            switch (PlaceActorAtYosyonkeEntrance((struct EntityBody *)roll)) {
                case 4:
                    if (IsGameFlagSet(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART)) {
                        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_A_LEFT_ALONE);
                        ClearGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART);
                    }
                    break;
                case 1:
                    BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_A_RUINS_OUTSIDE_CITY);
                    break;
            }
        } else if (IsGameFlagSet(FLAG_YOSYONKE_B_SCENE_4D_SEEN)) {
            spawn = &g_landingPadRollAfterScene4DSpawn;
            SpawnAndPlaceActor(spawn, &spawn->x, &roll);
        } else {
            spawn = &g_landingPadRollSpawn;
            SpawnAndPlaceActor(spawn, &spawn->x, &roll);
            if (PlaceActorAtYosyonkeEntrance((struct EntityBody *)roll) == 4) {
                BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_A_STOP_PLAYING_IN_SNOW);
            }
        }
    }
    ENTITY_START_STATE(self, 1);
    DoNothing(self);
}

/* 0x800E756C */
void PrepareYosyonkeA_Area(void)
{
    unsigned int cellIndex;
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
    SetAreaAutoNav(0, g_yosyonkeAAutoNavAreas, g_yosyonkeAAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress >= 1) {
        cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 63;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}

/* 0x800E7738 */
void UpdateYosyonkeA_JoesLab_Story0(StageEventState *state)
{
    EntityBody *entity;
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeAJoesLabModel, 1);
        SpawnStageEntities(&g_yosyonkeAJoesLabSpawns[0], 2);
        entity = SpawnStageEntity(&g_yosyonkeAJoesLabSpawns[2]);
        entity->previousRotation.pitch = 3920;
        entity->rotation.pitch = 3920;
        entity->previousRotation.heading = 3072;
        entity->rotation.heading = 3072;
        entity = SpawnStageEntity(&g_yosyonkeAJoesLabSpawns[3]);
        entity->previousRotation.pitch = 3784;
        entity->rotation.pitch = 3784;
        entity->previousRotation.heading = 3648;
        entity->rotation.heading = 3648;
        if (IsGameFlagSet(FLAG_JOES_LAB_SCENE_4F_SEEN)) {
            SpawnStageEntities(&g_yosyonkeAJoesLabSpawns[4], 1);
            state->step++;
            return;
        }
        if (IsGameFlagSet(FLAG_YOSYONKE_CITY_SCENE_4E_SEEN)) {
            SetGameFlag(FLAG_JOES_LAB_SCENE_4F_SEEN);
            SetGameFlag(FLAG_ROLL_AT_LANDING_PAD);
            StartEventScene(EVENT_SCENE_CALINCA_4F);
        }
        state->step++;
    }
}

/* 0x800E7880 */
void UpdateYosyonkeA_JoesLab_Story1To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeAJoesLabModel, 1);
        state->step++;
    }
}

/* 0x800E7834 */
void UpdateYosyonkeA_LandingPad_Story1To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeALandingPadEntities, 4);
        state->step++;
    }
}

/* 0x800EECE8 */
int SpawnAndPlaceActor(void *settings, void *placement, Actor **spawnedActor)
{
    void *actor;
    actor = CreateActor();
    *spawnedActor = actor;
    if (actor) {
        CopySpawnSettings(actor, settings);
        PlaceSpawnedEntity(*spawnedActor, placement, 0);
        return (*spawnedActor)->index;
    }
    return 0;
}

extern SmallEntityFunc g_yosyonkeLandingPadSpawnerStates[];

/* 0x800EEA38 */
void UpdateYosyonkeLandingPadSpawner(SmallEntity *self)
{
    g_yosyonkeLandingPadSpawnerStates[self->state](self);
}

extern MapTileTextures g_yosyonkeAMapTileTextures;
extern uint32_t g_yosyonkeAAreaFogLevels[];
extern MapRenderSettings g_yosyonkeAAreaDrawSettings[];
extern BackgroundLayerSettings **g_yosyonkeABackgroundLayers[];
extern uint32_t *g_yosyonkeABackdrops[];
extern EntitySpawn *g_yosyonkeAAreaEntities[];
extern AreaCamera g_yosyonkeAAreaCameras[];
extern AreaDoor *g_yosyonkeAAreaDoors[];

/* 0x800E7408 */
void EnterYosyonkeA_Area(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeAMapTileTextures,
                        g_yosyonkeAAreaFogLevels + g_gameplayState.location.bytes.area * 32,
                        &g_yosyonkeAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_yosyonkeABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareYosyonkeA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area != 0 ? 0 : DrawMinimapOutdoor;
}

/* 0x800EEBD4 */
uint32_t PlaceActorAtYosyonkeEntrance(EntityBody *actor)
{
    uint32_t entrance;
    if (g_player.position.components.x.parts.units == 0 && g_player.position.components.z.parts.units == 2560) {
        entrance = 1;
        actor->position.components.x.parts.units = 0;
        actor->position.components.z.parts.units = 2432;
        actor->rotation.heading = 2048;
    } else if (g_player.position.components.x.parts.units == 2080 &&
               g_player.position.components.z.parts.units == 1536) {
        entrance = 2;
        actor->position.components.x.parts.units = 2224;
        actor->position.components.z.parts.units = 1536;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == -1408 &&
               g_player.position.components.z.parts.units == 16) {
        entrance = 3;
        actor->position.components.x.parts.units = -1280;
        actor->position.components.z.parts.units = 16;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == 1536 &&
               g_player.position.components.z.parts.units == -2736) {
        entrance = 4;
        actor->position.components.x.parts.units = 1536;
        actor->position.components.z.parts.units = -2560;
        actor->rotation.heading = 0;
    } else {
        entrance = 5;
        actor->position.components.x.parts.units = 144;
        actor->position.components.z.parts.units = -112;
        actor->rotation.heading = 1744;
    }
    return entrance;
}
