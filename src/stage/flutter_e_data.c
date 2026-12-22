#include "area_camera.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "flutter_fire.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_effect_state_runners.h"
#include "scene_message_triggers.h"
#include "staff_roll_steps.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"

void RunDoorScene0(EventScene *scene);
void UpdateData_FlutterFire(Actor *self);
void UpdateFlutterFire(Model *self);
void UpdateFlutterExplosionFire(Model *self);

/* 0x800EEAD0 */
ModelFunc g_flutterEFireSubtypes[] = {
    UpdateFlutterFire,
    UpdateFlutterExplosionFire,
};

/* 0x800EEBDC */
UnitFunc g_flutterEUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCutsceneLightEffect_FlutterE,
};

/* 0x800EEC28 */
SmallEntityFunc g_flutterESmallTypes[] = {
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, UpdateMessageTrigger,
    0, RunDialogueTriggerEvent,
};

/* 0x800EEEA8 */
EventSceneStepFunc g_flutterEEventScenes[] = {
    RunDoorScene0,
};

/* clang-format off */
/* 0x800EECB8 */
EntitySpawn g_flutterEArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,                                 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 768, -1, 768, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,   SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x12, 0, 0, 0, { 0, 0, 0, 0 },   0,  0,   0,    0 },
    { LIST_END }
};

/* 0x800EECF4 */
EntitySpawn g_flutterEArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,                                 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -384, 0, 736, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,   SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x12, 0, 0, 0, { 0, 0, 0, 0 },    0, 0,   0, 0 },
    { LIST_END }
};

/* 0x800EED30 */
EntitySpawn g_flutterEArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,                                 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 128, 0, 736, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,   SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x12, 0, 0, 0, { 0, 0, 0, 0 },   0, 0,   0, 0 },
    { LIST_END }
};

/* 0x800EED6C */
EntitySpawn *g_flutterEAreaEntities[3] = { g_flutterEArea0Entities, g_flutterEArea1Entities, g_flutterEArea2Entities };

/* 0x800EED94 */
AreaDoor g_flutterEArea0Doors[6] = {
    { 0x01, 1, 0x00, 0, MESSAGE_FLUTTER_E_FIRES_STILL_BURNING, 0x1E, 1, { -256, 0, -448, 0 }, { -384, 0, 736, 0 } },
    { 0x05, 1, 0x00, 0, MESSAGE_FLUTTER_E_FIRE_DID_NOT_START_HERE, 0x1E, 0, { 856, 0, 768, 3072 },   { -384, 0, 736, 0 } },
    { 0x05, 1, 0x00, 0, MESSAGE_FLUTTER_E_FIRE_DID_NOT_START_HERE, 0x1E, 0, { -848, 0, 768, 1024 },  { -384, 0, 736, 0 } },
    { 0x05, 1, 0x00, 0, MESSAGE_FLUTTER_E_FIRE_DID_NOT_START_HERE, 0x1E, 0, { -256, 0, 960, 2048 },  { -384, 0, 736, 0 } },
    { 0x05, 1, 0x00, 0, MESSAGE_FLUTTER_E_FIRE_DID_NOT_START_HERE, 0x1E, 0, { -448, 0, 128, 1024 },  { -256, 0, 960, 0 } },
    { LIST_END }
};

/* 0x800EEE24 */
AreaDoor g_flutterEArea1Doors[3] = {
    { 0x02, 0, 0x00, 0, MESSAGE_FLUTTER_E_FIRE_DID_NOT_START_HERE, 0x1E, 0, { -368, 0, 848, 2048 },  { -252, 0, -352, 2048 } },
    { 0x03, 0, 0x00, 0, MESSAGE_FLUTTER_E_FIRES_STILL_BURNING, 0x1E, 2, { -384, 0, -320, 0 }, { 128, 0, 736, 0 } },
    { LIST_END }
};

/* 0x800EEE6C */
AreaDoor g_flutterEArea2Doors[2] = {
    { 0x04, 0, 0x00, 0, MESSAGE_FLUTTER_E_FIRES_STILL_BURNING, 0x1E, 1, { 128, 0, 832, 2048 }, { -384, 0, -224, 2048 } },
    { LIST_END }
};

/* 0x800EEE9C */
AreaDoor *g_flutterEAreaDoors[3] = { g_flutterEArea0Doors, g_flutterEArea1Doors, g_flutterEArea2Doors };

/* 0x800EED80 */
SpawnTrigger g_flutterENoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800EED88 */
SpawnTrigger *g_flutterESpawnTriggers[3] = {
    g_flutterENoSpawnTriggers,
    g_flutterENoSpawnTriggers,
    g_flutterENoSpawnTriggers,
};

/* clang-format on */

void UpdateData_FlutterFire_Variant1(Actor *self);

/* 0x800EE938 */
ActorFunc g_flutterEDataSubtypes[] = {
    UpdateData_FlutterFire,
    UpdateData_FlutterFire_Variant1,
};

extern ActorFunc g_flutterEEmptyActorSubtypes[];

/* 0x800EE940 */
ActorFunc *g_flutterEActorTypes[] = {
    g_flutterEEmptyActorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_flutterEDataSubtypes,
};

void UpdateFlutterFireFlames(Model *self);

/* 0x800EEAD8 */
ModelFunc g_flutterEFireFlamesSubtypes[] = {
    UpdateFlutterFireFlames,
};

/* 0x800EEADC */
ModelFunc *g_flutterEModelTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_flutterEFireSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_flutterEFireFlamesSubtypes,
};

void FlutterSceneEffects_StartArcAndBounce(Unit *self);
void ArcAndBounceOffMap(Unit *self);
void DespawnUnit(Unit *unit);

/* 0x800F0358 */
UnitFunc g_flutterSceneEffectArcAndBounceStates[] = {
    FlutterSceneEffects_StartArcAndBounce,
    ArcAndBounceOffMap,
    DespawnUnit,
};

extern UnitFunc g_flutterSceneEffectOrangeTintStates[];
extern UnitFunc g_flutterSceneEffectRisingSpriteStates[];
extern UnitFunc g_flutterSceneEffectArcAndSpawnStates[];
extern UnitFunc g_flutterSceneEffectWhiteFlashStates[];
extern UnitFunc g_flutterSceneEffectArcUntilCollisionStates[];
extern UnitFunc g_flutterSceneEffectTrailStates[];

/* 0x800F0370 */
UnitFunc *g_flutterECutsceneLightEffectStates[] = {
    g_flutterSceneEffectOrangeTintStates,
    g_flutterSceneEffectRisingSpriteStates,
    g_flutterSceneEffectArcAndSpawnStates,
    g_flutterSceneEffectWhiteFlashStates,
    g_flutterSceneEffectArcUntilCollisionStates,
    g_flutterSceneEffectArcAndBounceStates,
    g_flutterSceneEffectTrailStates,
};

void FlutterEvent0D_A_Part0Cue0(EventScene *scene);
void FlutterEvent0D_A_Part0Cue1(EventScene *scene);

/* 0x800F0D28 */
EventStep g_flutterEvent0DTimeline0[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent0D_A_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, FlutterEvent0D_A_Part0Cue1),
    EVENT_END,
};

/* 0x800EE934 */
ActorFunc g_flutterEEmptyActorSubtypes[1] = { 0 };

/* 0x800EEBD8 */
SceneObjectFunc g_flutterEObjectTypes[] = {
    0,
};

/* 0x800EECA0 */
BackgroundLayerSettings **g_flutterEBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EECAC */
uint32_t *g_flutterEBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800EED78 */
GroupSpawn *g_flutterESpawnGroups[] = {
    0,
    0,
};

/* 0x800EEEAC */
AreaCamera g_flutterEAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EEED0 */
MapTileTextures g_flutterEMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EEFD0 */
uint32_t g_flutterEFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF050 */
MapRenderSettings g_flutterEAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

/* 0x800EF0BC */
/* An empty voice clip table; the stage setup sets g_stageVoiceClips to 0 instead. */
MainDiscSegment g_flutterEVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800EF0C4 */
MainDiscSegment g_flutterEVoiceClipsHigh[36] = {
    { 9, 0, 0, { { 0x80, 0, 352 } } },    { 9, 0, 352, { { 0x80, 0, 1024 } } }, { 9, 0, 0, { { 0x81, 0, 353 } } },
    { 9, 0, 352, { { 0x81, 0, 1057 } } }, { 9, 0, 0, { { 0x82, 0, 770 } } },    { 9, 0, 0, { { 0x83, 0, 1091 } } },
    { 9, 0, 0, { { 0x84, 0, 1316 } } },   { 9, 0, 0, { { 0x85, 0, 773 } } },    { 9, 0, 0, { { 0x86, 0, 998 } } },
    { 9, 0, 0, { { 0x87, 0, 647 } } },    { 9, 0, 0, { { 0x88, 0, 1192 } } },   { 9, 0, 0, { { 0x89, 0, 1193 } } },
    { 9, 0, 0, { { 0x8A, 0, 1226 } } },   { 9, 0, 0, { { 0x8B, 0, 1291 } } },   { 9, 0, 0, { { 0x8C, 0, 524 } } },
    { 9, 0, 0, { { 0x8D, 0, 525 } } },    { 9, 0, 0, { { 0x8E, 0, 334 } } },    { 9, 0, 320, { { 0x8E, 0, 750 } } },
    { 9, 0, 0, { { 0x8F, 0, 815 } } },    { 9, 0, 0, { { 0x90, 0, 432 } } },    { 9, 0, 0, { { 0x91, 0, 1105 } } },
    { 9, 0, 0, { { 0x92, 0, 1202 } } },   { 9, 0, 0, { { 0x93, 0, 979 } } },    { 9, 0, 0, { { 0x94, 0, 820 } } },
    { 9, 0, 0, { { 0x95, 0, 789 } } },    { 9, 0, 0, { { 0x96, 0, 982 } } },    { 9, 0, 0, { { 0x97, 0, 1015 } } },
    { 9, 0, 0, { { 0x98, 0, 1112 } } },   { 9, 0, 0, { { 0x99, 0, 217 } } },    { 9, 0, 0, { { 0x9A, 0, 890 } } },
    { 9, 0, 0, { { 0x9B, 0, 603 } } },    { 9, 0, 0, { { 0x9C, 0, 924 } } },    { 9, 0, 0, { { 0x9D, 0, 797 } } },
    { 9, 0, 0, { { 0x9E, 0, 542 } } },    { 9, 0, 0, { { 0x9F, 0, 415 } } },    { 9, 0, 384, { { 0x9F, 0, 1119 } } },
};
#else
/* 0x800EF0C4 */
MainDiscSegment g_flutterEVoiceClipsHigh[36] = {
    { 9, 0, 0, { { 0x80, 0, 352 } } },   { 9, 0, 352, { { 0x80, 0, 992 } } }, { 9, 0, 0, { { 0x81, 0, 353 } } },
    { 9, 0, 352, { { 0x81, 0, 961 } } }, { 9, 0, 0, { { 0x82, 0, 770 } } },   { 9, 0, 0, { { 0x83, 0, 1091 } } },
    { 9, 0, 0, { { 0x84, 0, 1316 } } },  { 9, 0, 0, { { 0x85, 0, 773 } } },   { 9, 0, 0, { { 0x86, 0, 998 } } },
    { 9, 0, 0, { { 0x87, 0, 647 } } },   { 9, 0, 0, { { 0x88, 0, 1192 } } },  { 9, 0, 0, { { 0x89, 0, 1193 } } },
    { 9, 0, 0, { { 0x8A, 0, 1226 } } },  { 9, 0, 0, { { 0x8B, 0, 1291 } } },  { 9, 0, 0, { { 0x8C, 0, 524 } } },
    { 9, 0, 0, { { 0x8D, 0, 525 } } },   { 9, 0, 0, { { 0x8E, 0, 334 } } },   { 9, 0, 320, { { 0x8E, 0, 750 } } },
    { 9, 0, 0, { { 0x8F, 0, 719 } } },   { 9, 0, 0, { { 0x90, 0, 432 } } },   { 9, 0, 0, { { 0x91, 0, 1105 } } },
    { 9, 0, 0, { { 0x92, 0, 1202 } } },  { 9, 0, 0, { { 0x93, 0, 979 } } },   { 9, 0, 0, { { 0x94, 0, 820 } } },
    { 9, 0, 0, { { 0x95, 0, 789 } } },   { 9, 0, 0, { { 0x96, 0, 982 } } },   { 9, 0, 0, { { 0x97, 0, 1015 } } },
    { 9, 0, 0, { { 0x98, 0, 1112 } } },  { 9, 0, 0, { { 0x99, 0, 217 } } },   { 9, 0, 0, { { 0x9A, 0, 826 } } },
    { 9, 0, 0, { { 0x9B, 0, 475 } } },   { 9, 0, 0, { { 0x9C, 0, 668 } } },   { 9, 0, 0, { { 0x9D, 0, 605 } } },
    { 9, 0, 0, { { 0x9E, 0, 446 } } },   { 9, 0, 0, { { 0x9F, 0, 415 } } },   { 9, 0, 384, { { 0x9F, 0, 927 } } },
};
#endif

/* 0x800F0C20 */
extern signed char g_quadrantDirections[5];

/* 0x800F0C25 - unused bytes */
#if MML2_REGION_JP
uint8_t g_flutterEQuadrantDirectionsPadding = 0x18;
uint16_t g_flutterEQuadrantDirectionsPadding2 = 0x0003;
#else
uint8_t g_flutterEQuadrantDirectionsPadding = 0;
uint16_t g_flutterEQuadrantDirectionsPadding2 = 0x2442;
#endif

/* 0x800F0C28 */
EntitySpawn g_flutterEvent0DScript0Entity[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x0A, 0x63, 1, 0, 0, { 0, 0, 0, 0 }, 192, 0, 128, 3072 },
};

/* 0x800F0C3C */
EntitySpawn g_flutterEvent0DScript1Entity[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x0A, 0x63, 1, 1, 0, { 0, 0, 0, 0 }, 160, 0, 304, 3072 },
};

void UpdateFlutterE_Deck(StageEventState *state);
void UpdateFlutterE_LivingRoom(StageEventState *state);
void UpdateFlutterE_Kitchen(StageEventState *state);

/* 0x800EF1E4 */
StageAreaUpdate g_flutterEAreaScripts[] = {
    UpdateFlutterE_Deck,
    UpdateFlutterE_LivingRoom,
    UpdateFlutterE_Kitchen,
};

/* 0x800F0E5C */
FlutterFireState *g_flutterFireCounters = 0;

/* 0x800EF3BC */
EntitySpawn g_flutterEKitchenData[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x0A, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 168, 0, 144, 2048 },
};

/* clang-format off */
/* 0x800EF3D0 */
EntitySpawn g_flutterEUnusedKitchenDialogueTrigger[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { MESSAGE_FLUTTER_E_FIRE_EXTINGUISHER_ASK, 0, 1, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_flutter_e_data[] = {
    {"DAT/ST1ET.BIN", &g_flutterFireCounters, sizeof(g_flutterFireCounters)},
    {0},
};
