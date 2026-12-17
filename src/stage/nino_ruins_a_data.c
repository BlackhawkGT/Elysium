#include "background_layer_data.h"
#include "area_signal.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_trigger_controllers.h"
#include "miitan_callbacks.h"
#include "runtime_stage_records.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "player.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "collision_shape.h"
#include "scene_script.h"
#include "main_disc.h"
#include "nino_ruins_map.h"

void UpdateExplosionFlash(Unit *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateBola_NinoRuinsA_Variant1(Actor *self);
void UpdateKlaymoor_NinoRuins(Actor *self);
void UpdateKlaymoor_NinoRuins_Variant1(Actor *self);
void UpdateKlaymoor_NinoRuins_Variant2(Actor *self);
void UpdateKlaymoor_NinoRuins_Variant3(Actor *self);
void UpdateKlaymoor_NinoRuins_Variant4(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateUnderwaterBubbles(Model *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateKlaymoorProjectile(SceneObject *callbackSelf);
void UpdateColorBurstUnit(Unit *unit);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene9(EventScene *scene);
void RunEventScene14(EventScene *scene);
void UpdateNinoRuinsA_Area0(StageEventState *state);
void UpdateNinoRuinsA_Area1(StageEventState *state);
void UpdateNinoRuinsA_Area3(StageEventState *state);
void UpdateNinoRuinsA_Area4(StageEventState *state);
void UpdateNinoRuinsA_Area5(StageEventState *state);
void NinoRuinsA_DoNothing(StageEventState *state);
void NinoRuinsA_DoNothing2(StageEventState *state);
void NinoRuinsA_DoNothing3(StageEventState *state);
void NinoRuinsA_DoNothing4(StageEventState *state);
void NinoRuinsA_DoNothing5(StageEventState *state);
void NinoRuinsA_DoNothing6(StageEventState *state);
void NinoRuinsA_DoNothing7(StageEventState *state);

/* 0x800F8CD8 in DAT/ST3501T.BIN */
ActorFunc g_ninoRuinsATownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x800F8CDC in DAT/ST3501T.BIN */
ActorFunc g_ninoRuinsAKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800F8CE0 in DAT/ST3501T.BIN */
ActorFunc g_ninoRuinsABolaSubtypes[] = {
    0,
    UpdateBola_NinoRuinsA_Variant1,
};

/* 0x800F8CE8 in DAT/ST3501T.BIN */
ActorFunc g_ninoRuinsAKlaymoorSubtypes[] = {
    UpdateKlaymoor_NinoRuins,          UpdateKlaymoor_NinoRuins_Variant1, UpdateKlaymoor_NinoRuins_Variant2,
    UpdateKlaymoor_NinoRuins_Variant3, UpdateKlaymoor_NinoRuins_Variant4,
};

/* 0x800F8E00 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F8E04 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsAMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800F8E08 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800F8E10 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsAModelType48Subtypes[] = {
    UpdateUnderwaterBubbles,
};

/* 0x800F8F74 in DAT/ST3501T.BIN */
SceneObjectFunc g_ninoRuinsAObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateStraightBullet,     0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateKlaymoorProjectile,
};

/* 0x800F9010 in DAT/ST3501T.BIN */
UnitFunc g_ninoRuinsAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateExplosionFlash, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9050 in DAT/ST3501T.BIN */
SmallEntityFunc g_ninoRuinsASmallTypes[] = {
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
    0, UpdateLockedDoorPaletteFades,
    0, 0,
    0, 0,
    0, UpdateMessageTrigger,
    0, 0,
    0, 0,
};

/* 0x800F9484 in DAT/ST3501T.BIN */
EventSceneStepFunc g_ninoRuinsAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, RunEventScene9, 0, 0, 0, 0, RunEventScene14, 0,
};

/* 0x800F99C4 in DAT/ST3501T.BIN */
StageAreaUpdate g_ninoRuinsAAreaUpdatesStory10[] = {
    UpdateNinoRuinsA_Area0, UpdateNinoRuinsA_Area1, NinoRuinsA_DoNothing7,
    UpdateNinoRuinsA_Area3, UpdateNinoRuinsA_Area4, UpdateNinoRuinsA_Area5,
};

/* 0x800F99DC in DAT/ST3501T.BIN */
StageAreaUpdate g_ninoRuinsAAreaUpdatesStory11To20[] = {
    NinoRuinsA_DoNothing,  NinoRuinsA_DoNothing2, NinoRuinsA_DoNothing3,
    NinoRuinsA_DoNothing4, NinoRuinsA_DoNothing5, NinoRuinsA_DoNothing6,
};

void UpdateNinoRuinsDoorKey(Model *self);
void UpdateExtendingBeam(Model *self);

/* 0x800F8E0C in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsAModelType40Subtypes[] = {
    UpdateNinoRuinsDoorKey,
};

/* 0x800F8E14 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsAModelType56Subtypes[] = {
    UpdateExtendingBeam,
};

/* 0x800F8CD4 in DAT/ST35T.BIN */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_ninoRuinsAEmptyActorSubtypes[1] = { 0 };

/* 0x800F8CFC in DAT/ST3501T.BIN */
ActorFunc *g_ninoRuinsAActorTypes[64] = {
    /* 0x00 */ g_ninoRuinsAEmptyActorSubtypes,
    g_ninoRuinsATownspersonSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    g_ninoRuinsAKuruguruSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    g_ninoRuinsABolaSubtypes,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    g_ninoRuinsAKlaymoorSubtypes,
    0,
    0,
    0,
    0,
    0
};

/* 0x800F8DFC in DAT/ST35T.BIN */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ninoRuinsAEmptyModelSubtypes[1] = { 0 };

/* 0x800F8E18 in DAT/ST3501T.BIN */
ModelFunc *g_ninoRuinsAModelTypes[87] = {
    /* 0x00 */ g_ninoRuinsAEmptyModelSubtypes,
    0,
    0,
    g_ninoRuinsARisingSmokeSubtypes,
    g_ninoRuinsAMiitanSubtypes,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    g_ninoRuinsARuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ g_ninoRuinsAModelType40Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x48 */ g_ninoRuinsAModelType48Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsAModelType56Subtypes
};

/* 0x800F92A8 in DAT/ST35T.BIN */
GroupSpawn g_ninoRuinsASpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F92C0 in DAT/ST3501T.BIN */
GroupSpawn *g_ninoRuinsASpawnGroups[1] = { g_ninoRuinsASpawnGroup0 };

/* 0x800F92C4 in DAT/ST35T.BIN */
SpawnTrigger g_ninoRuinsAArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F92D4 in DAT/ST3501T.BIN */
SpawnTrigger *g_ninoRuinsASpawnTriggers[6] = { g_ninoRuinsAArea0SpawnTriggers, g_ninoRuinsAArea0SpawnTriggers,
                                               g_ninoRuinsAArea0SpawnTriggers, g_ninoRuinsAArea0SpawnTriggers,
                                               g_ninoRuinsAArea0SpawnTriggers, g_ninoRuinsAArea0SpawnTriggers };

/* 0x800F92EC in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 1, { 0, 0, 2000, 2048 }, { 0, 0, -464, 2048 } },
    { 0x01, 0, 0, 0, MESSAGE_NINO_RUINS_A_CANNOT_CLIMB_NOW, 0x19, 1, { 0, 0, -2796, 0 }, { 0, -32, -608, 0 } },
    { LIST_END },
};

/* 0x800F9334 in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 0, { 0, 0, -464, 0 }, { 0, 0, 2000, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 0, { 0, 0, 1024, 0 }, { 0, 0, 1024, 0 } },
    { LIST_END },
};

/* 0x800F937C in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea2Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 7, { 0, 0, -512, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800F93AC in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 4, { 0, 0, 464, 2048 }, { 0, 0, -4048, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x38, 12, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800F93F4 in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 3, { 0, 0, -4048, 0 }, { 0, 0, 464, 0 } },
    { 0x01, 1, 0, 0, MESSAGE_NINO_RUINS_A_TWO_KEYHOLES, 0x35, 5, { 0, 0, 4048, 2048 }, { 0, 0, -3024, 2048 } },
    { LIST_END },
};

/* 0x800F943C in DAT/ST35T.BIN */
AreaDoor g_ninoRuinsAArea5Doors[2] = {
    { 0x01, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 4, { 0, 0, -3024, 0 }, { 0, 0, 4048, 0 } },
    { LIST_END },
};

/* 0x800F946C in DAT/ST3501T.BIN */
AreaDoor *g_ninoRuinsAAreaDoors[6] = { g_ninoRuinsAArea0Doors, g_ninoRuinsAArea1Doors, g_ninoRuinsAArea2Doors,
                                       g_ninoRuinsAArea3Doors, g_ninoRuinsAArea4Doors, g_ninoRuinsAArea5Doors };

extern StageAreaUpdate g_ninoRuinsAAreaUpdatesStory0To9[];

/* 0x800F9A0C in DAT/ST3501T.BIN and DAT/ST35T.BIN */
StageAreaUpdate *g_ninoRuinsAAreaUpdates[21] = {
    g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,
    g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,
    g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory0To9,
    g_ninoRuinsAAreaUpdatesStory0To9,   g_ninoRuinsAAreaUpdatesStory10,     g_ninoRuinsAAreaUpdatesStory11To20,
    g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20,
    g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20,
    g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20, g_ninoRuinsAAreaUpdatesStory11To20,
};

/* 0x800F99F4 in DAT/ST3501T.BIN */
StageAreaUpdate g_ninoRuinsAAreaUpdatesStory0To9[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800F9764 in DAT/ST35T.BIN */
PaletteFadeKey g_ninoRuinsAPaletteFade0Steps[3] = {
    { 0xA0, 0x00, 1, 0 },
    { 0xA1, 0x00, 30, 0 },
    { 0xA2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800F9770 in DAT/ST35T.BIN */
PaletteFadeKey g_ninoRuinsAPaletteFade1Steps[3] = {
    { 0xB0, 0x00, 1, 0 },
    { 0xB1, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800F99B4 in DAT/ST3501T.BIN */
StagePaletteFade g_ninoRuinsAPaletteFades[2] = { { g_ninoRuinsAPaletteFade0Steps, 0 },
                                                 { g_ninoRuinsAPaletteFade1Steps, 0 } };

/* clang-format off */
/* 0x800F9100 */
EntitySpawn g_ninoRuinsAArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   0, -1, -2688,  2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 0, 0, { MESSAGE_NINO_RUINS_A_SECOND_KEY_HERE, 0, 10, 0 }, 0,  0,     0, 0x591 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F913C */
EntitySpawn g_ninoRuinsAArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 }, 0,  0, 1024, 0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9178 */
EntitySpawn g_ninoRuinsAArea2Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -1,    0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 },     0,  0, -512,  2048 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 7, 0, { MESSAGE_NINO_RUINS_A_WATER_BELOW, 0, 10, 0 }, 144, -1,   -1, 0x592 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F91C8 */
EntitySpawn g_ninoRuinsAArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 9, 0, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9204 */
EntitySpawn g_ninoRuinsAArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_NINO_RUINS_A_KEY_AT_PASSAGE_END, 0, 10, 0 }, 0, 0, 0, 0x593 }, /* message trigger */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9254 */
EntitySpawn g_ninoRuinsAArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* 0x800F9290 in DAT/ST3501T.BIN */
EntitySpawn *g_ninoRuinsAAreaEntities[6] = {
    g_ninoRuinsAArea0Entities, g_ninoRuinsAArea1Entities, g_ninoRuinsAArea2Entities,
    g_ninoRuinsAArea3Entities, g_ninoRuinsAArea4Entities, g_ninoRuinsAArea5Entities,
};

extern MapItemMarker g_ninoRuinsNoMapMarkers[];
extern MapItemMarker g_ninoRuinsRoom9MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom11MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom12MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom18MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom31MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom33MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom38MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom43MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom45MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom47MapMarkers[];

/* 0x800FADB0 */
MapItemMarker *g_ninoRuinsMapMarkers[] = {
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom9MapMarkers,  g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom11MapMarkers,
    g_ninoRuinsRoom12MapMarkers, g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom18MapMarkers, g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom31MapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom33MapMarkers, g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom38MapMarkers, g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom43MapMarkers,
    g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom45MapMarkers, g_ninoRuinsNoMapMarkers,     g_ninoRuinsRoom47MapMarkers,
    g_ninoRuinsNoMapMarkers,
};

/* 0x800F90D0 */
BackgroundLayerSettings **g_ninoRuinsABackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F90E8 */
uint32_t *g_ninoRuinsABackdrops[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F94C4 */
AreaCamera g_ninoRuinsAAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F950C */
MapTileTextures g_ninoRuinsAMapTileTextures = {
    { { 0, 0, 31, 0 },    { 32, 0, 63, 0 },  { 64, 0, 95, 0 },   { 96, 0, 127, 0 },  { 128, 0, 159, 0 },
      { 160, 0, 191, 0 }, { 0, 32, 31, 32 }, { 32, 32, 63, 32 }, { 64, 32, 95, 32 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 } },
    { { 32, 33, 40, 41 }, { 16, 17, 24, 25 }, { 34, 35, 42, 43 }, { 36, 37, 44, 45 }, { 48, 49, 56, 57 },
      { 20, 21, 28, 29 }, { 18, 19, 26, 27 }, { 50, 51, 58, 59 }, { 52, 53, 60, 61 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 } },
};

/* 0x800F960C */
uint32_t g_ninoRuinsAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F968C */
MapRenderSettings g_ninoRuinsAAreaDrawSettings[6] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 6, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};

#if MML2_REGION_JP
/* 0x800F977C */
MainDiscSegment g_ninoRuinsAVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5523 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10303 } } },  { 5, 0, 10296, { { 0x7, 0, 11287 } } },
    { 5, 0, 11280, { { 0x7, 0, 13943 } } },
};
#else
/* 0x800F977C */
MainDiscSegment g_ninoRuinsAVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5563 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10383 } } },  { 5, 0, 10376, { { 0x7, 0, 11367 } } },
    { 5, 0, 11360, { { 0x7, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F9814 */
MainDiscSegment g_ninoRuinsAVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1600 } } },    { 6, 0, 1600, { { 0x80, 0, 2592 } } }, { 6, 0, 0, { { 0x81, 0, 705 } } },
    { 6, 0, 704, { { 0x81, 0, 1089 } } },  { 6, 0, 0, { { 0x82, 0, 770 } } },     { 6, 0, 768, { { 0x82, 0, 1090 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 484 } } },
    { 6, 0, 480, { { 0x84, 0, 740 } } },   { 6, 0, 0, { { 0x85, 0, 229 } } },     { 6, 0, 224, { { 0x85, 0, 453 } } },
    { 6, 0, 0, { { 0x86, 0, 198 } } },     { 6, 0, 192, { { 0x86, 0, 806 } } },   { 6, 0, 0, { { 0x87, 0, 839 } } },
    { 6, 0, 832, { { 0x87, 0, 1127 } } },  { 6, 0, 0, { { 0x88, 0, 680 } } },     { 6, 0, 672, { { 0x88, 0, 1224 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1449 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 844 } } },     { 6, 0, 832, { { 0x8C, 0, 1644 } } },  { 6, 0, 0, { { 0x8D, 0, 589 } } },
    { 6, 0, 576, { { 0x8D, 0, 1613 } } },  { 6, 0, 0, { { 0x8E, 0, 1518 } } },    { 6, 0, 1504, { { 0x8E, 0, 2062 } } },
    { 6, 0, 0, { { 0x8F, 0, 1039 } } },    { 6, 0, 1024, { { 0x8F, 0, 2863 } } }, { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 658 } } },     { 6, 0, 640, { { 0x92, 0, 1202 } } },  { 6, 0, 0, { { 0x93, 0, 1107 } } },
    { 6, 0, 1088, { { 0x93, 0, 2099 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 3092 } } },
    { 6, 0, 0, { { 0x95, 0, 501 } } },     { 6, 0, 480, { { 0x95, 0, 1749 } } },  { 6, 0, 0, { { 0x96, 0, 1686 } } },
    { 6, 0, 1664, { { 0x96, 0, 2262 } } }, { 6, 0, 0, { { 0x97, 0, 919 } } },     { 6, 0, 896, { { 0x97, 0, 2135 } } },
    { 6, 0, 0, { { 0x98, 0, 632 } } },
};
#else
/* 0x800F9814 */
MainDiscSegment g_ninoRuinsAVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1376 } } },    { 6, 0, 1376, { { 0x80, 0, 2240 } } }, { 6, 0, 0, { { 0x81, 0, 641 } } },
    { 6, 0, 640, { { 0x81, 0, 897 } } },   { 6, 0, 0, { { 0x82, 0, 738 } } },     { 6, 0, 736, { { 0x82, 0, 962 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 356 } } },
    { 6, 0, 352, { { 0x84, 0, 612 } } },   { 6, 0, 0, { { 0x85, 0, 197 } } },     { 6, 0, 192, { { 0x85, 0, 421 } } },
    { 6, 0, 0, { { 0x86, 0, 166 } } },     { 6, 0, 160, { { 0x86, 0, 774 } } },   { 6, 0, 0, { { 0x87, 0, 679 } } },
    { 6, 0, 672, { { 0x87, 0, 967 } } },   { 6, 0, 0, { { 0x88, 0, 456 } } },     { 6, 0, 448, { { 0x88, 0, 872 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1353 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 748 } } },     { 6, 0, 736, { { 0x8C, 0, 1388 } } },  { 6, 0, 0, { { 0x8D, 0, 525 } } },
    { 6, 0, 512, { { 0x8D, 0, 1453 } } },  { 6, 0, 0, { { 0x8E, 0, 1166 } } },    { 6, 0, 1152, { { 0x8E, 0, 1614 } } },
    { 6, 0, 0, { { 0x8F, 0, 719 } } },     { 6, 0, 704, { { 0x8F, 0, 2191 } } },  { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 594 } } },     { 6, 0, 576, { { 0x92, 0, 1042 } } },  { 6, 0, 0, { { 0x93, 0, 1043 } } },
    { 6, 0, 1024, { { 0x93, 0, 1811 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 2516 } } },
    { 6, 0, 0, { { 0x95, 0, 469 } } },     { 6, 0, 448, { { 0x95, 0, 1301 } } },  { 6, 0, 0, { { 0x96, 0, 1206 } } },
    { 6, 0, 1184, { { 0x96, 0, 1782 } } }, { 6, 0, 0, { { 0x97, 0, 631 } } },     { 6, 0, 608, { { 0x97, 0, 1687 } } },
    { 6, 0, 0, { { 0x98, 0, 504 } } },
};
#endif

/* 0x800F999C */
AreaSignal g_ninoRuinsAAreaSignals[3] = {
    { 0x13A0020, 0, 0 },
    { 0x4260040, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F9A60 - the second Klaymoor is also area 0's */
/* clang-format off */
NinoRuinsAArea5Spawns g_ninoRuinsAArea5Spawns = {
    {
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -512, 2048 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, -512, 2048 },
    },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 1, 0, { 1, 0, 209, 3 }, 0, -256, 2736, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9A9C */
EntitySpawn g_ninoRuinsAArea3Npc[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, -384, 0, 128, 0 },
};
/* clang-format on */

/* 0x800FA294 */
CollisionCylinder g_ninoRuinsADoorKeyExtraCollisionShapes[1] = {
    { 0, 0, 0, 256, -512, 512 },
};

/* 0x800FA490 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FA4C8 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FA4F0 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FA518 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FA540 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FA594 */
EntitySpawn g_ninoRuinsEvent15Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, -1664, 2048 },
};

/* 0x800FA6F4 */
EntitySpawn g_ninoRuinsEvent16Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 2, 0, 0, { 0, 0, 0, 0 }, 0, 0, -1664, 2048 },
};

/* 0x800FA7FC */
EntitySpawn g_ninoRuinsEvent17Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 3, 0, 0, { 0, 0, 0, 0 }, 0, -768, 0, 2048 },
};

/* 0x800FA954 */
EntitySpawn g_ninoRuinsEvent19Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3A, 4, 0, 0, { 0, 0, 0, 0 }, 0, 0, -2048, 2048 },
};

/* 0x800FA968 */
EntitySpawn g_ninoRuinsEvent19Bola[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x24, 1, 0, 0, { 0, 0, 0, 0 }, 144, -192, -1984, 1792 },
};

/* 0x800FAD00 */
MapItemMarker g_ninoRuinsNoMapMarkers[1] = {
    { MAP_MARKERS_END },
};

/* 0x800FAD08 */
MapItemMarker g_ninoRuinsRoom9MapMarkers[2] = {
    { 0x2A0, 0, 2304, 1024 },
    { MAP_MARKERS_END },
};

/* 0x800FAD18 */
MapItemMarker g_ninoRuinsRoom11MapMarkers[2] = {
    { 0x2A1, 0, 2048, 2304 },
    { MAP_MARKERS_END },
};

/* 0x800FAD28 */
MapItemMarker g_ninoRuinsRoom12MapMarkers[2] = {
    { 0x2A2, 0, -1024, 0 },
    { MAP_MARKERS_END },
};

/* 0x800FAD38 */
MapItemMarker g_ninoRuinsRoom18MapMarkers[2] = {
    { 0x2A3, 0, 0, 1024 },
    { MAP_MARKERS_END },
};

/* 0x800FAD48 */
MapItemMarker g_ninoRuinsRoom31MapMarkers[2] = {
    { 0x2A4, 0, 0, 1024 },
    { MAP_MARKERS_END },
};

/* 0x800FAD58 */
MapItemMarker g_ninoRuinsRoom33MapMarkers[2] = {
    { 0x2A5, 0, -2304, 512 },
    { MAP_MARKERS_END },
};

/* 0x800FAD68 */
MapItemMarker g_ninoRuinsRoom38MapMarkers[2] = {
    { 0x2A6, 0, 0, 3328 },
    { MAP_MARKERS_END },
};

/* 0x800FAD78 */
MapItemMarker g_ninoRuinsRoom43MapMarkers[2] = {
    { 0x2A7, 0, 0, -2176 },
    { MAP_MARKERS_END },
};

/* 0x800FAD88 */
MapItemMarker g_ninoRuinsRoom45MapMarkers[2] = {
    { 0x2A8, 0, -1024, 0 },
    { MAP_MARKERS_END },
};

/* 0x800FAD98 */
MapItemMarker g_ninoRuinsRoom47MapMarkers[3] = {
    { 0x3EA, 0, -3072, 0 },
    { 0x2A9, 0, 2048, 2048 },
    { MAP_MARKERS_END },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ruins_a_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAActorTypes, sizeof(g_ninoRuinsAActorTypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea0Doors, sizeof(g_ninoRuinsAArea0Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea0Entities, sizeof(g_ninoRuinsAArea0Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea0SpawnTriggers, sizeof(g_ninoRuinsAArea0SpawnTriggers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea1Doors, sizeof(g_ninoRuinsAArea1Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea1Entities, sizeof(g_ninoRuinsAArea1Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea2Doors, sizeof(g_ninoRuinsAArea2Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea2Entities, sizeof(g_ninoRuinsAArea2Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea3Doors, sizeof(g_ninoRuinsAArea3Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea3Entities, sizeof(g_ninoRuinsAArea3Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea3Npc, sizeof(g_ninoRuinsAArea3Npc)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea4Doors, sizeof(g_ninoRuinsAArea4Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea4Entities, sizeof(g_ninoRuinsAArea4Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea5Doors, sizeof(g_ninoRuinsAArea5Doors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea5Entities, sizeof(g_ninoRuinsAArea5Entities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAArea5Spawns, sizeof(g_ninoRuinsAArea5Spawns)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaCameras, sizeof(g_ninoRuinsAAreaCameras)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaDoors, sizeof(g_ninoRuinsAAreaDoors)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaDrawSettings, sizeof(g_ninoRuinsAAreaDrawSettings)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaEntities, sizeof(g_ninoRuinsAAreaEntities)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaSignals, sizeof(g_ninoRuinsAAreaSignals)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaUpdates, sizeof(g_ninoRuinsAAreaUpdates)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory0To9, sizeof(g_ninoRuinsAAreaUpdatesStory0To9)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory10, sizeof(g_ninoRuinsAAreaUpdatesStory10)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory11To20, sizeof(g_ninoRuinsAAreaUpdatesStory11To20)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsABackdrops, sizeof(g_ninoRuinsABackdrops)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsABackgroundLayers, sizeof(g_ninoRuinsABackgroundLayers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsABolaSubtypes, sizeof(g_ninoRuinsABolaSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsADoorKeyExtraCollisionShapes, sizeof(g_ninoRuinsADoorKeyExtraCollisionShapes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAEmptyActorSubtypes, sizeof(g_ninoRuinsAEmptyActorSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAEmptyModelSubtypes, sizeof(g_ninoRuinsAEmptyModelSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAEventScenes, sizeof(g_ninoRuinsAEventScenes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAFogLevels, sizeof(g_ninoRuinsAFogLevels)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAKlaymoorSubtypes, sizeof(g_ninoRuinsAKlaymoorSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAKuruguruSubtypes, sizeof(g_ninoRuinsAKuruguruSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAMapTileTextures, sizeof(g_ninoRuinsAMapTileTextures)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAMiitanSubtypes, sizeof(g_ninoRuinsAMiitanSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAModelType40Subtypes, sizeof(g_ninoRuinsAModelType40Subtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAModelType48Subtypes, sizeof(g_ninoRuinsAModelType48Subtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAModelType56Subtypes, sizeof(g_ninoRuinsAModelType56Subtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAModelTypes, sizeof(g_ninoRuinsAModelTypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAObjectTypes, sizeof(g_ninoRuinsAObjectTypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAPaletteFade0Steps, sizeof(g_ninoRuinsAPaletteFade0Steps)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAPaletteFade1Steps, sizeof(g_ninoRuinsAPaletteFade1Steps)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAPaletteFades, sizeof(g_ninoRuinsAPaletteFades)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsARisingSmokeSubtypes, sizeof(g_ninoRuinsARisingSmokeSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsARuinsElevatorSubtypes, sizeof(g_ninoRuinsARuinsElevatorSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsASmallTypes, sizeof(g_ninoRuinsASmallTypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsASpawnGroup0, sizeof(g_ninoRuinsASpawnGroup0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsASpawnGroups, sizeof(g_ninoRuinsASpawnGroups)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsASpawnTriggers, sizeof(g_ninoRuinsASpawnTriggers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsATownspersonSubtypes, sizeof(g_ninoRuinsATownspersonSubtypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAUnitTypes, sizeof(g_ninoRuinsAUnitTypes)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAVoiceClips, sizeof(g_ninoRuinsAVoiceClips)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsAVoiceClipsHigh, sizeof(g_ninoRuinsAVoiceClipsHigh)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15Klaymoor, sizeof(g_ninoRuinsEvent15Klaymoor)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent16Klaymoor, sizeof(g_ninoRuinsEvent16Klaymoor)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17Klaymoor, sizeof(g_ninoRuinsEvent17Klaymoor)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19Bola, sizeof(g_ninoRuinsEvent19Bola)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19Klaymoor, sizeof(g_ninoRuinsEvent19Klaymoor)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsMapMarkers, sizeof(g_ninoRuinsMapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsNoMapMarkers, sizeof(g_ninoRuinsNoMapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom11MapMarkers, sizeof(g_ninoRuinsRoom11MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom12MapMarkers, sizeof(g_ninoRuinsRoom12MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom18MapMarkers, sizeof(g_ninoRuinsRoom18MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom31MapMarkers, sizeof(g_ninoRuinsRoom31MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom33MapMarkers, sizeof(g_ninoRuinsRoom33MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom38MapMarkers, sizeof(g_ninoRuinsRoom38MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom43MapMarkers, sizeof(g_ninoRuinsRoom43MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom45MapMarkers, sizeof(g_ninoRuinsRoom45MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom47MapMarkers, sizeof(g_ninoRuinsRoom47MapMarkers)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsRoom9MapMarkers, sizeof(g_ninoRuinsRoom9MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAActorTypes, sizeof(g_ninoRuinsAActorTypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea0Doors, sizeof(g_ninoRuinsAArea0Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea0Entities, sizeof(g_ninoRuinsAArea0Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea0SpawnTriggers, sizeof(g_ninoRuinsAArea0SpawnTriggers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea1Doors, sizeof(g_ninoRuinsAArea1Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea1Entities, sizeof(g_ninoRuinsAArea1Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea2Doors, sizeof(g_ninoRuinsAArea2Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea2Entities, sizeof(g_ninoRuinsAArea2Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea3Doors, sizeof(g_ninoRuinsAArea3Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea3Entities, sizeof(g_ninoRuinsAArea3Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea3Npc, sizeof(g_ninoRuinsAArea3Npc)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea4Doors, sizeof(g_ninoRuinsAArea4Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea4Entities, sizeof(g_ninoRuinsAArea4Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea5Doors, sizeof(g_ninoRuinsAArea5Doors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea5Entities, sizeof(g_ninoRuinsAArea5Entities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAArea5Spawns, sizeof(g_ninoRuinsAArea5Spawns)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaCameras, sizeof(g_ninoRuinsAAreaCameras)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaDoors, sizeof(g_ninoRuinsAAreaDoors)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaDrawSettings, sizeof(g_ninoRuinsAAreaDrawSettings)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaEntities, sizeof(g_ninoRuinsAAreaEntities)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaSignals, sizeof(g_ninoRuinsAAreaSignals)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaUpdates, sizeof(g_ninoRuinsAAreaUpdates)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory0To9, sizeof(g_ninoRuinsAAreaUpdatesStory0To9)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory10, sizeof(g_ninoRuinsAAreaUpdatesStory10)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAAreaUpdatesStory11To20, sizeof(g_ninoRuinsAAreaUpdatesStory11To20)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsABackdrops, sizeof(g_ninoRuinsABackdrops)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsABackgroundLayers, sizeof(g_ninoRuinsABackgroundLayers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsABolaSubtypes, sizeof(g_ninoRuinsABolaSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsADoorKeyExtraCollisionShapes, sizeof(g_ninoRuinsADoorKeyExtraCollisionShapes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAEmptyActorSubtypes, sizeof(g_ninoRuinsAEmptyActorSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAEmptyModelSubtypes, sizeof(g_ninoRuinsAEmptyModelSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAEventScenes, sizeof(g_ninoRuinsAEventScenes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAFogLevels, sizeof(g_ninoRuinsAFogLevels)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAKlaymoorSubtypes, sizeof(g_ninoRuinsAKlaymoorSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAKuruguruSubtypes, sizeof(g_ninoRuinsAKuruguruSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAMapTileTextures, sizeof(g_ninoRuinsAMapTileTextures)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAMiitanSubtypes, sizeof(g_ninoRuinsAMiitanSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAModelType40Subtypes, sizeof(g_ninoRuinsAModelType40Subtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAModelType48Subtypes, sizeof(g_ninoRuinsAModelType48Subtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAModelType56Subtypes, sizeof(g_ninoRuinsAModelType56Subtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAModelTypes, sizeof(g_ninoRuinsAModelTypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAObjectTypes, sizeof(g_ninoRuinsAObjectTypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAPaletteFade0Steps, sizeof(g_ninoRuinsAPaletteFade0Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAPaletteFade1Steps, sizeof(g_ninoRuinsAPaletteFade1Steps)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAPaletteFades, sizeof(g_ninoRuinsAPaletteFades)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsARisingSmokeSubtypes, sizeof(g_ninoRuinsARisingSmokeSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsARuinsElevatorSubtypes, sizeof(g_ninoRuinsARuinsElevatorSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsASmallTypes, sizeof(g_ninoRuinsASmallTypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsASpawnGroup0, sizeof(g_ninoRuinsASpawnGroup0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsASpawnGroups, sizeof(g_ninoRuinsASpawnGroups)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsASpawnTriggers, sizeof(g_ninoRuinsASpawnTriggers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsATownspersonSubtypes, sizeof(g_ninoRuinsATownspersonSubtypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAUnitTypes, sizeof(g_ninoRuinsAUnitTypes)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAVoiceClips, sizeof(g_ninoRuinsAVoiceClips)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsAVoiceClipsHigh, sizeof(g_ninoRuinsAVoiceClipsHigh)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15Klaymoor, sizeof(g_ninoRuinsEvent15Klaymoor)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent16Klaymoor, sizeof(g_ninoRuinsEvent16Klaymoor)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17Klaymoor, sizeof(g_ninoRuinsEvent17Klaymoor)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19Bola, sizeof(g_ninoRuinsEvent19Bola)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19Klaymoor, sizeof(g_ninoRuinsEvent19Klaymoor)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsMapMarkers, sizeof(g_ninoRuinsMapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsNoMapMarkers, sizeof(g_ninoRuinsNoMapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom11MapMarkers, sizeof(g_ninoRuinsRoom11MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom12MapMarkers, sizeof(g_ninoRuinsRoom12MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom18MapMarkers, sizeof(g_ninoRuinsRoom18MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom31MapMarkers, sizeof(g_ninoRuinsRoom31MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom33MapMarkers, sizeof(g_ninoRuinsRoom33MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom38MapMarkers, sizeof(g_ninoRuinsRoom38MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom43MapMarkers, sizeof(g_ninoRuinsRoom43MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom45MapMarkers, sizeof(g_ninoRuinsRoom45MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom47MapMarkers, sizeof(g_ninoRuinsRoom47MapMarkers)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsRoom9MapMarkers, sizeof(g_ninoRuinsRoom9MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsNoMapMarkers, sizeof(g_ninoRuinsNoMapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom11MapMarkers, sizeof(g_ninoRuinsRoom11MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom12MapMarkers, sizeof(g_ninoRuinsRoom12MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom18MapMarkers, sizeof(g_ninoRuinsRoom18MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom31MapMarkers, sizeof(g_ninoRuinsRoom31MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom33MapMarkers, sizeof(g_ninoRuinsRoom33MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom38MapMarkers, sizeof(g_ninoRuinsRoom38MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom43MapMarkers, sizeof(g_ninoRuinsRoom43MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom45MapMarkers, sizeof(g_ninoRuinsRoom45MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom47MapMarkers, sizeof(g_ninoRuinsRoom47MapMarkers)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsRoom9MapMarkers, sizeof(g_ninoRuinsRoom9MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsMapMarkers, sizeof(g_ninoRuinsMapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsNoMapMarkers, sizeof(g_ninoRuinsNoMapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom11MapMarkers, sizeof(g_ninoRuinsRoom11MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom12MapMarkers, sizeof(g_ninoRuinsRoom12MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom18MapMarkers, sizeof(g_ninoRuinsRoom18MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom31MapMarkers, sizeof(g_ninoRuinsRoom31MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom33MapMarkers, sizeof(g_ninoRuinsRoom33MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom38MapMarkers, sizeof(g_ninoRuinsRoom38MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom43MapMarkers, sizeof(g_ninoRuinsRoom43MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom45MapMarkers, sizeof(g_ninoRuinsRoom45MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom47MapMarkers, sizeof(g_ninoRuinsRoom47MapMarkers)},
    {"DAT/ST37T.BIN", (void *)&g_ninoRuinsRoom9MapMarkers, sizeof(g_ninoRuinsRoom9MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsMapMarkers, sizeof(g_ninoRuinsMapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsNoMapMarkers, sizeof(g_ninoRuinsNoMapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom11MapMarkers, sizeof(g_ninoRuinsRoom11MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom12MapMarkers, sizeof(g_ninoRuinsRoom12MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom18MapMarkers, sizeof(g_ninoRuinsRoom18MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom31MapMarkers, sizeof(g_ninoRuinsRoom31MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom33MapMarkers, sizeof(g_ninoRuinsRoom33MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom38MapMarkers, sizeof(g_ninoRuinsRoom38MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom43MapMarkers, sizeof(g_ninoRuinsRoom43MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom45MapMarkers, sizeof(g_ninoRuinsRoom45MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom47MapMarkers, sizeof(g_ninoRuinsRoom47MapMarkers)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsRoom9MapMarkers, sizeof(g_ninoRuinsRoom9MapMarkers)},
    {0},
};
