#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_area.h"
#include "flutter_map.h"
#include "flutter_room_models.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "linked_entity_watcher.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libgpu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E7268 */
void PrepareFlutterB_Area(void)
{
    int flagSet;
    signed char i;
    SetAreaAutoNav(0xFF, 0, 0);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_currentArea == 1) {
        flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_WALLPAPER);
        if (flagSet != 0) {
            MoveFlutterBTextureBlock();
        }
    }
    i = 0;
    do {
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
    } while (++i < 32);
}

/* 0x800E72F4 */
void UpdateFlutterB(void)
{
    StageEventState *state = &g_stageEventState;
    GameplayState *gameplay;
    if (state->subStep == 0) {
        g_flutterBAreaScripts[g_currentArea]();
        state->subStep++;
    } else {
        gameplay = &g_gameplayState;
        if (gameplay->location.bytes.area == 1)
            g_flutterBAreaScripts[gameplay->location.bytes.area]();
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_FLUTTER_DIARY_REQUESTED) != 0) {
        SetupEventScene(EVENT_SCENE_ROLLS_DIARY);
    }
}

/* 0x800E7040 */
void SetupFlutterB(void)
{
    g_actorTypes = g_flutterBActorTypes;
    g_modelTypes = g_flutterBModelTypes;
    g_objectTypes = g_flutterBObjectTypes;
    g_unitTypes = g_flutterBUnitTypes;
    g_smallTypes = g_flutterBSmallTypes;
    g_stageSpawnTriggers = g_flutterBSpawnTriggers;
    g_stageSpawnGroups = g_flutterBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_flutterBEventScenes;
    g_stageEventScene30 = 0;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_FLUTTER, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapFlutter;
}

/* 0x800E7630 */
void MoveFlutterBTextureBlock(void)
{
    uint32_t *orderingTable;
    uint32_t *packet;
    RECT rect;
    packet = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[7];
    rect.x = 704;
    rect.y = 256;
    rect.w = 16;
    rect.h = 96;
    SetDrawMove((DR_MOVE *)packet, &rect, 320, 320);
    *packet = *orderingTable | 0x5000000;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 6;
    g_nextPacket = packet;
}

/* 0x800E7138 */
void EnterFlutterB_Area(int mode)
{
    LoadMapRenderHeader(&g_flutterBMapTileTextures, g_flutterBFogLevels,
                        &g_flutterBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_flutterBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_flutterBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_flutterBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_flutterBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareFlutterB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_flutterBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E759C */
void SpawnFlutterRoomModel(EntitySpawn *placement)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = placement->flags;
        *(uint32_t *)&model->type = *(uint32_t *)&placement->type;
        model->spawn.spawnSettings = *(uint32_t *)&placement->settings;
        model->position.components.x.value = (int)placement->x << 16;
        model->position.components.y.value = (int)placement->y << 16;
        model->position.components.z.value = (int)placement->z << 16;
        model->rotation.heading = placement->heading;
        model->rotation.roll = 0;
        model->rotation.pitch = 0;
    }
}

/* 0x800E73CC */
void UpdateFlutterB_MegaMansRoom(void)
{
    FlutterRollsRoomSpawns *roomModels = &g_flutterRollsRoomSpawns;
    int flagSet;
    flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_COMIC_BOOK);
    if (flagSet != 0) {
        SpawnFlutterRoomModel(&roomModels->props[FLUTTER_ROOM_COMIC_BOOK].entity.spawn);
    }
    flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_GAME_CARTRIDGE);
    if (flagSet != 0) {
        SpawnFlutterRoomModel(&roomModels->props[FLUTTER_ROOM_GAME_CARTRIDGE].entity.spawn);
    }
}

/* 0x800E7548 */
void UpdateFlutterB_BarrellsRoom(void)
{
    FlutterRollsRoomSpawns *roomModels = &g_flutterRollsRoomSpawns;
    int flagSet;
    flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_PAINTING);
    if (flagSet != 0) {
        SpawnFlutterRoomModel(&roomModels->props[FLUTTER_ROOM_PAINTING].entity.spawn);
    }
    flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_VASE);
    if (flagSet != 0) {
        SpawnFlutterRoomModel(&roomModels->props[FLUTTER_ROOM_VASE].entity.spawn);
    }
}

/* 0x800E7420 */
void UpdateFlutterB_RollsRoom(void)
{
    int flagSet;
    Actor *actor;
    RoomEntitySpawn *placement;
    if (g_stageEventSubstep == 0) {
        placement = &g_flutterRollsRoomSpawns.props[0].entity;
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_1_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 0 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_2_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 1 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLLS_ROOM_PROP_3_SHOWN);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 2 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_HOUSEPLANT);
        if (flagSet != 0) {
            SpawnFlutterRoomModel((EntitySpawn *)((uint8_t *)placement + 3 * sizeof(RoomPropSpawn)));
        }
        flagSet = IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE);
        if (flagSet == 0) {
            flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
            if (flagSet != 0) {
                placement = &g_flutterRollsRoomSpawns.roll;
                actor = CreateActor();
                if (actor != 0) {
                    actor->flags = placement->spawn.flags;
                    *(uint32_t *)&actor->type = placement->words.type;
                    actor->spawn.spawnSettings = placement->words.settings;
                    actor->position.components.x.value = (int)placement->words.x * 65536;
                    actor->position.components.y.value = (int)placement->words.y * 65536;
                    actor->position.components.z.value = (int)placement->words.z * 65536;
                    actor->rotation.heading = placement->words.heading;
                    actor->rotation.roll = 0;
                    actor->rotation.pitch = 0;
                }
            }
        }
    }
}
