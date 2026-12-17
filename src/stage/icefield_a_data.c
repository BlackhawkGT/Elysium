#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "main_disc.h"
#include "message_trigger_controllers.h"
#include "object_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_message_triggers.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateIcefieldAurora(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateGroundDebris(Unit *state);
void UpdateSnowlbitShot(SceneObject *self);
void UpdateEnergyBallShot(SceneObject *self);
void RunEventScene13(EventScene *scene);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateJakko(Actor *self);
void UpdateHorokko(Actor *self);
void UpdateSnowlbit(Actor *self);
void UpdatePoh(Actor *self);
void UpdateBirdbot(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateIcefieldDropship(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateExplosivePod(SceneObject *self);
void IcefieldA_UpdateAnimatedSpriteUnit(Unit *state);
void UpdateColorBurstUnit(Unit *unit);
void UpdateSnowstormOverlay(Unit *self);
void IcefieldA_UpdateAnimatedSpriteUnit2(Unit *state);
void RunEventScene9(EventScene *scene);

/* 0x800F6A40 in DAT/ST1001T.BIN */
ActorFunc g_icefieldATownspersonSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800F6A44 in DAT/ST1001T.BIN */
ActorFunc g_icefieldAJakkoSubtypes[] = {
    UpdateJakko,
};

/* 0x800F6A48 in DAT/ST1001T.BIN */
ActorFunc g_icefieldAHorokkoSubtypes[] = {
    UpdateHorokko,
};

/* 0x800F6A4C in DAT/ST1001T.BIN */
ActorFunc g_icefieldASnowlbitSubtypes[] = {
    UpdateSnowlbit,
};

/* 0x800F6A50 in DAT/ST1001T.BIN */
ActorFunc g_icefieldAPohSubtypes[] = {
    UpdatePoh,
};

/* 0x800F6A54 in DAT/ST1001T.BIN */
ActorFunc g_icefieldABirdbotSubtypes[] = {
    UpdateBirdbot,
};

/* 0x800F6A58 in DAT/ST1001T.BIN */
ActorFunc g_icefieldAFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800F6A5C in DAT/ST1001T.BIN */
ActorFunc g_icefieldADropshipSubtypes[] = {
    UpdateIcefieldDropship,
};

/* 0x800F6B44 in DAT/ST1001T.BIN */
ModelFunc g_icefieldARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F6B48 in DAT/ST1001T.BIN */
ModelFunc g_icefieldACapsuleSubtypes[] = {
    UpdateIcefieldCapsule,
};

/* 0x800F6BC4 in DAT/ST1001T.BIN */
SceneObjectFunc g_icefieldAObjectTypes[] = {
    UpdateEnergyBallShot, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateSnowlbitShot,
};

/* 0x800F6BF8 in DAT/ST1001T.BIN */
UnitFunc g_icefieldAUnitTypes[] = {
    0, UpdateGroundDebris, 0, 0, 0, 0, 0, 0, UpdateEnergyBallBurst, UpdateSnowstormOverlay, 0, UpdateIcefieldAurora,
};

/* 0x800F6C28 in DAT/ST1001T.BIN */
SmallEntityFunc g_icefieldASmallTypes[] = {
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

/* 0x800F7840 in DAT/ST1001T.BIN */
EventSceneStepFunc g_icefieldAEventScenes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene9, 0, 0, 0, RunEventScene13,
};

extern ActorFunc g_icefieldATownspersonSubtypes[];
extern ActorFunc g_icefieldAJakkoSubtypes[];
extern ActorFunc g_icefieldAHorokkoSubtypes[];
extern ActorFunc g_icefieldASnowlbitSubtypes[];
extern ActorFunc g_icefieldAPohSubtypes[];
extern ActorFunc g_icefieldABirdbotSubtypes[];
extern ActorFunc g_icefieldAFlutterSubtypes[];
extern ActorFunc g_icefieldADropshipSubtypes[];
extern ModelFunc g_icefieldARisingSmokeSubtypes[];
extern ModelFunc g_icefieldACapsuleSubtypes[];

/* 0x800F6A3C in DAT/ST10T.BIN */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_icefieldAEmptyActorSubtypes[1] = { 0 };

/* 0x800F6A60 in DAT/ST1001T.BIN */
ActorFunc *g_icefieldAActorTypes[56] = {
    g_icefieldAEmptyActorSubtypes,  /* 0x00 */
    g_icefieldATownspersonSubtypes, /* 0x01 */
    0,                              /* 0x02 */
    g_icefieldAJakkoSubtypes,       /* 0x03 */
    0,                              /* 0x04 */
    g_icefieldAHorokkoSubtypes,     /* 0x05 */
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
    0,                           /* 0x06..0x16 */
    g_icefieldASnowlbitSubtypes, /* 0x17 */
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
    0,                      /* 0x18..0x28 */
    g_icefieldAPohSubtypes, /* 0x29 */
    0,
    0,                          /* 0x2A..0x2B */
    g_icefieldABirdbotSubtypes, /* 0x2C */
    0,
    0,
    0,                          /* 0x2D..0x2F */
    g_icefieldAFlutterSubtypes, /* 0x30 */
    0,
    0,
    0,
    0,
    0,
    0,                          /* 0x31..0x36 */
    g_icefieldADropshipSubtypes /* 0x37 */
};

/* 0x800F6B40 in DAT/ST10T.BIN */
/* Unused model type 0 has one null subtype. */
ModelFunc g_icefieldAEmptyModelSubtypes[1] = { 0 };

/* 0x800F6B4C in DAT/ST1001T.BIN */
ModelFunc *g_icefieldAModelTypes[30] = {
    g_icefieldAEmptyModelSubtypes, /* 0x00 */
    0,
    0,                              /* 0x01..0x02 */
    g_icefieldARisingSmokeSubtypes, /* 0x03 */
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
    0,                         /* 0x04..0x1C */
    g_icefieldACapsuleSubtypes /* 0x1D */
};

/* 0x800F6CA8 in DAT/ST10T.BIN */
uint32_t g_icefieldAOpeningAreas0To1Sky[97] = {
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00B84894, 0x00B84894, 0x00B05088,
    0x00B05088, 0x00A45878, 0x00A45878, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0xFFFFFFFF
};

/* 0x800F6E2C in DAT/ST1001T.BIN */
uint32_t *g_icefieldAOpeningBackdrops[2] = { g_icefieldAOpeningAreas0To1Sky, g_icefieldAOpeningAreas0To1Sky };

/* clang-format off */
/* 0x800F6FC0 in DAT/ST10T.BIN */
EntitySpawn g_icefieldAArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, -13312, 2048 },
    { LIST_END }
};

/* 0x800F6FE8 in DAT/ST10T.BIN */
EntitySpawn g_icefieldAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1, -256, 2048 },
    { LIST_END }
};

/* 0x800F7010 in DAT/ST1001T.BIN */
EntitySpawn *g_icefieldAAreaEntities[2] = { g_icefieldAArea0Entities, g_icefieldAArea1Entities };

/* 0x800F7018 in DAT/ST10T.BIN */
GroupSpawn g_icefieldASpawnGroup0[9] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 1092,  -778, -3445, 0, 1 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 2013,  -784, -2586, 0, 2 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 },  802,  -754, -1660, 0, 3 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 2780,  -987,  3455, 0, 4 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 1756,  -928,  3775, 0, 5 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 2268,  -910,  4255, 0, 6 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 1619,  -913,  5778, 0, 7 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 2051, -1024,  7332, 0, 8 },
    { LIST_END }
};

/* 0x800F70F0 in DAT/ST10T.BIN */
GroupSpawn g_icefieldASpawnGroup1[9] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1795, -1012,   7287, 2004,  9 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 2461,  -892,   5308, 2004, 10 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1348,  -865,   1106, 2320, 11 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1981,  -819,    797, 2320, 12 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 2357,  -702,   -274, 2320, 13 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1062,  -769,  -3713, 2008, 14 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1773,  -833,  -4341, 2008, 15 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE | 0x02, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, 1955, -1024, -11088, 2008, 16 },
    { LIST_END }
};

/* 0x800F71C8 in DAT/ST1001T.BIN */
GroupSpawn *g_icefieldASpawnGroups[2] = { g_icefieldASpawnGroup0, g_icefieldASpawnGroup1 };

/* 0x800F71D0 in DAT/ST10T.BIN */
SpawnTrigger g_icefieldANoSpawnTriggers[1] = {
    { LIST_END }
};

/* 0x800F71D8 in DAT/ST1001T.BIN */
SpawnTrigger *g_icefieldASpawnTriggers[2] = { g_icefieldANoSpawnTriggers, g_icefieldANoSpawnTriggers };

/* 0x800F77A8 in DAT/ST10T.BIN */
AreaDoor g_icefieldAArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 2256, -880, -13056, 3072 }, { 192, -1, -384, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x10, 1, { 5376, -1696, 9472, 3072 },  { -1792, -936, -3328, 3072 } },
    { LIST_END }
};

/* 0x800F77F0 in DAT/ST10T.BIN */
AreaDoor g_icefieldAArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x10, 0, { -3328, -1744, -3328, 1024 }, { 3840, -976, 9472, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x11, 0, { 4864, -1920, 5888, 2048 },   { 3328, -1841, -11520, 2048 } },
    { LIST_END }
};

/* 0x800F7838 in DAT/ST1001T.BIN */
AreaDoor *g_icefieldAAreaDoors[2] = { g_icefieldAArea0Doors, g_icefieldAArea1Doors };

/* 0x800F7890 in DAT/ST1001T.BIN */
MapTileTextures g_icefieldAMapTileTextures = {
    {
        { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
        { 0xC0, 0x20, 0xDF, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xE0, 0x40, 0xFF, 0x40 }, { 0xE0, 0x60, 0xFF, 0x60 },
        { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x40, 0x7F, 0x40 },
        { 0xC0, 0x80, 0xDF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 },
        { 0x40, 0xA0, 0x5F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
        { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
        { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
        { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0x00, 0xE0, 0x1F, 0xE0 }
    },
    {
        { 0x00, 0x09, 0x08, 0x09 }, { 0x09, 0x09, 0x89, 0x89 }, { 0x06, 0x07, 0x01, 0x02 }, { 0x04, 0x05, 0x03, 0x09 },
        { 0xC7, 0x47, 0x07, 0x04 }, { 0x87, 0x86, 0xC7, 0x07 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x10, 0x11, 0x1A, 0x1B },
        { 0x10, 0x14, 0x1A, 0x1C }, { 0x10, 0x15, 0x1D, 0x09 }, { 0x16, 0x11, 0x09, 0x1E }, { 0x12, 0xDE, 0x1D, 0x09 },
        { 0x26, 0x27, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x66, 0x26, 0x26 },
        { 0x28, 0x28, 0x28, 0x29 }, { 0x68, 0x28, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
        { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x10, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
        { 0x10, 0x11, 0x18, 0x30 }, { 0x35, 0x36, 0x3D, 0x3E }, { 0x34, 0x34, 0x34, 0x34 }, { 0x29, 0x2A, 0x2C, 0x2D },
        { 0x34, 0x32, 0x6D, 0x34 }, { 0x31, 0x34, 0xAD, 0x34 }, { 0x2B, 0x11, 0x32, 0x33 }, { 0x10, 0x28, 0x30, 0x31 }
    }
};

extern uint32_t g_icefieldAAreas0To1Sky[];

/* 0x800F6FB8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
uint32_t *g_icefieldABackdrops[2] = {
    g_icefieldAAreas0To1Sky,
    g_icefieldAAreas0To1Sky,
};

/* 0x800F71E0 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
EncounterEnemy g_icefieldAEncounterEnemies[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 0, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 0, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 1, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 0, 0, 0 } },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 1, 0, 0 } },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 2, 0, 0 } },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 3, 0, 0 } },
};
/* clang-format on */

/* 0x800F7234 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter0Members[4] = { 0, 0, 0, -1 };

/* 0x800F7238 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter1Members[8] = { 0, 0, 0, 0, -1, -1, -1, -1 };

/* 0x800F7240 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter2Members[4] = { 2, 2, 2, -1 };

/* 0x800F7244 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter3Members[8] = { 2, 2, 2, 2, 2, -1, -1, -1 };

/* 0x800F724C in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter4Members[8] = { 1, 1, 1, 1, -1, -1, -1, -1 };

/* 0x800F7254 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter5Members[8] = { 2, 2, 2, 2, 2, 2, 2, -1 };

/* 0x800F725C in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter6Members[12] = { 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };

/* 0x800F7268 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
signed char g_icefieldAEncounter7Members[8] = { 3, 4, 5, 6, -1, -1, -1, -1 };

/* clang-format off */
/* 0x800F7270 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
Encounter g_icefieldAEncounterList[8] = {
    { g_icefieldAEncounter0Members, 0x0020,  800,  800,  90 },
    { g_icefieldAEncounter1Members, 0x0020,  800,  800,  90 },
    { g_icefieldAEncounter2Members, 0x0010, 2000, 1000,  90 },
    { g_icefieldAEncounter3Members, 0x0010, 2000, 1000,  90 },
    { g_icefieldAEncounter4Members, 0x0001, 2000, 1600, 150 },
    { g_icefieldAEncounter5Members, 0x0010, 2000, 1000,  90 },
    { g_icefieldAEncounter6Members, 0x0000,  800,  800,  90 },
    { g_icefieldAEncounter7Members, 0x0040,  800,  800,  90 },
};
/* clang-format on */

/* 0x800F72D0 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
uint8_t g_icefieldAEncounterPicks[32] = { 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7,
                                          0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7 };

/* clang-format off */
/* 0x800F72F0 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation0Spots[9] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    {  576, 0,  -612, 0 },
    {  640, 0,  -325, 0 },
    {  419, 0,   -72, 0 },
    { -320, 0,  -861, 0 },
    { -480, 0,  -604, 0 },
    { -543, 0,  -346, 0 },
    { -415, 0,   -24, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7338 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation1Spots[8] = {
    {  -896, 0,  -256, 0 },
    {  -768, 0,  -512, 0 },
    {  -704, 0,  -768, 0 },
    {  -640, 0, -1024, 0 },
    { -1088, 0,  -256, 0 },
    { -1024, 0,  -512, 0 },
    {  -960, 0,  -768, 0 },
    {  -896, 0, -1024, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7378 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation2Spots[8] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    {  160, 0, -256, 0 },
    {  320, 0,  -64, 0 },
    {  160, 0,   64, 0 },
    { -416, 0, -320, 0 },
    { -224, 0, -160, 0 },
    { -224, 0,  128, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F73B8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation3Spots[8] = {
    {  896, 0,  -256, 0 },
    {  768, 0,  -512, 0 },
    {  704, 0,  -768, 0 },
    {  640, 0, -1024, 0 },
    { 1088, 0,  -256, 0 },
    { 1024, 0,  -512, 0 },
    {  960, 0,  -768, 0 },
    {  896, 0, -1024, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F73F8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation8Spots[4] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    { -320, 0,  -861, 0 },
    {  576, 0,  -612, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7418 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation9Spots[4] = {
    {  -896, 0, -256, 0 },
    {  -768, 0, -512, 0 },
    { -1024, 0, -512, 0 },
    {  -704, 0, -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7438 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation10Spots[4] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    { -416, 0, -320, 0 },
    {  160, 0, -256, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7458 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation11Spots[4] = {
    {  896, 0, -256, 0 },
    {  768, 0, -512, 0 },
    { 1024, 0, -512, 0 },
    {  704, 0, -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7478 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation12Spots[4] = {
    {    0, 0, -1024, 0 },
    {  576, 0,  -612, 0 },
    { -480, 0,  -604, 0 },
    {  419, 0,   -72, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7498 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation13Spots[4] = {
    {  -896, 0, -256, 0 },
    {  -704, 0, -768, 0 },
    {  -960, 0, -768, 0 },
    { -1088, 0, -256, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F74B8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation14Spots[4] = {
    { -192, 0, -480, 0 },
    {  160, 0, -256, 0 },
    { -224, 0, -160, 0 },
    {  160, 0,   64, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F74D8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation15Spots[4] = {
    {  896, 0, -256, 0 },
    {  704, 0, -768, 0 },
    {  960, 0, -768, 0 },
    { 1088, 0, -256, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F74F8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation4Spots[7] = {
    {    0, 0, -1524, 0 },
    { -256, 0, -1102, 0 },
    {  256, 0, -1102, 0 },
    { -428, 0, -1355, 0 },
    {  428, 0, -1355, 0 },
    { -568, 0,  -925, 0 },
    {  568, 0,  -924, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7530 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation7Spots[6] = {
    { 2062, 0,  1074, 3072 },
    { 2386, 0,   514, 3072 },
    { 2707, 0,   -54, 3072 },
    { 2985, 0,  -735, 3072 },
    { 3335, 0, -1481, 3072 },
    { 3777, 0, -2195, FORMATION_LAST | 0x0C00 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7560 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation5Spots[6] = {
    { -2062, 0,  1074, 1024 },
    { -2386, 0,   514, 1024 },
    { -2707, 0,   -54, 1024 },
    { -2985, 0,  -735, 1024 },
    { -3335, 0, -1481, 1024 },
    { -3777, 0, -2195, FORMATION_LAST | 0x0400 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7590 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation6Spots[7] = {
    {    0, 0, 3024, 2048 },
    {  256, 0, 2602, 2048 },
    { -256, 0, 2602, 2048 },
    {  428, 0, 2855, 2048 },
    { -428, 0, 2855, 2048 },
    {  568, 0, 2424, 2048 },
    { -568, 0, 2425, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F75C8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation16Spots[4] = {
    { -128, 0, -3584, 0 },
    { -256, 0, -3328, 0 },
    { -384, 0, -3072, 0 },
    { -512, 0, -2816, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F75E8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation19Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7608 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation17Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7628 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation18Spots[4] = {
    { -192, 0, -1536, 2048 },
    { -320, 0, -1280, 2048 },
    { -448, 0, -1024, 2048 },
    { -576, 0,  -768, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7648 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation20Spots[4] = {
    { 128, 0, -3584, 0 },
    { 256, 0, -3328, 0 },
    { 384, 0, -3072, 0 },
    { 512, 0, -2816, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7668 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation23Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7688 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation21Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F76A8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationSpot g_icefieldAFormation22Spots[4] = {
    { 192, 0, -1536, 2048 },
    { 320, 0, -1280, 2048 },
    { 448, 0, -1024, 2048 },
    { 576, 0,  -768, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F76C8 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
Formation g_icefieldAFormations[24] = {
    { g_icefieldAFormation0Spots,  2, 0x0F, 0 },
    { g_icefieldAFormation1Spots,  1, 0x14, 0 },
    { g_icefieldAFormation2Spots,  3, 0x0F, 0 },
    { g_icefieldAFormation3Spots,  1, 0x14, 0 },
    { g_icefieldAFormation4Spots,  4, 0x0F, 0 },
    { g_icefieldAFormation5Spots,  4, 0x14, 0 },
    { g_icefieldAFormation6Spots,  4, 0x0F, 0 },
    { g_icefieldAFormation7Spots,  4, 0x14, 0 },
    { g_icefieldAFormation8Spots,  2, 0x0F, 0 },
    { g_icefieldAFormation9Spots,  1, 0x14, 0 },
    { g_icefieldAFormation10Spots, 3, 0x0F, 0 },
    { g_icefieldAFormation11Spots, 1, 0x14, 0 },
    { g_icefieldAFormation12Spots, 2, 0x0F, 0 },
    { g_icefieldAFormation13Spots, 1, 0x14, 0 },
    { g_icefieldAFormation14Spots, 3, 0x0F, 0 },
    { g_icefieldAFormation15Spots, 1, 0x14, 0 },
    { g_icefieldAFormation16Spots, 0, 0x0F, 0 },
    { g_icefieldAFormation17Spots, 0, 0x14, 0 },
    { g_icefieldAFormation18Spots, 0, 0x0F, 0 },
    { g_icefieldAFormation19Spots, 0, 0x14, 0 },
    { g_icefieldAFormation20Spots, 0, 0x00, 0 },
    { g_icefieldAFormation21Spots, 0, 0x00, 0 },
    { g_icefieldAFormation22Spots, 0, 0x00, 0 },
    { g_icefieldAFormation23Spots, 0, 0x00, 0 },
};
/* clang-format on */

/* 0x800F7788 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
FormationRange g_icefieldAFormationRanges[6] = { { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 1 }, { 4, 2 }, { 0, 0 } };

/* 0x800F7794 in DAT/ST1001T.BIN and DAT/ST10T.BIN */
StageEncounters g_icefieldAEncounters = { g_icefieldAEncounterEnemies, g_icefieldAEncounterList,
                                          g_icefieldAEncounterPicks, g_icefieldAFormations,
                                          g_icefieldAFormationRanges };

extern StageAreaUpdate g_emptyTwoAreaUpdates[];
extern StageAreaUpdate g_icefieldAAreaUpdatesStory1[];
extern StageAreaUpdate g_icefieldAAreaUpdatesStory2To20[];

/* 0x800F7B40 */
StageAreaUpdate *g_icefieldAStageAreaEvents[] = {
    g_emptyTwoAreaUpdates,
    g_icefieldAAreaUpdatesStory1,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
    g_icefieldAAreaUpdatesStory2To20,
};

/* 0x800F6CA0 */
BackgroundLayerSettings **g_icefieldABackgroundLayers[] = {
    0,
    0,
};

/* 0x800F6E34 */
uint32_t g_icefieldAAreas0To1Sky[97] = {
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xFFFFFFFF,
};

/* 0x800F7878 */
AreaCamera g_icefieldAAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F7990 */
uint32_t g_icefieldAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800F7A10 */
MapRenderSettings g_icefieldAAreaDrawSettings[2] = {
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

/* 0x800F7A58 - unused bytes */
uint32_t g_icefieldAAreaDrawSettingsPadding[2] = { 0, 0 };

#if MML2_REGION_JP
/* 0x800F7A60 */
MainDiscSegment g_icefieldAVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 480 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 3426 } } },
    { 11, 0, 0, { { 0x83, 0, 1219 } } }, { 11, 0, 0, { { 0x84, 0, 644 } } },  { 11, 0, 0, { { 0x85, 0, 1061 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1511 } } }, { 11, 0, 0, { { 0x88, 0, 680 } } },
    { 11, 0, 0, { { 0x89, 0, 425 } } },  { 11, 0, 0, { { 0x8A, 0, 522 } } },  { 11, 0, 0, { { 0x8B, 0, 1291 } } },
    { 11, 0, 0, { { 0x8C, 0, 3052 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 622 } } },
    { 11, 0, 0, { { 0x8F, 0, 2063 } } }, { 11, 0, 0, { { 0x90, 0, 784 } } },  { 11, 0, 0, { { 0x91, 0, 753 } } },
};
#else
/* 0x800F7A60 */
MainDiscSegment g_icefieldAVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 448 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 2210 } } },
    { 11, 0, 0, { { 0x83, 0, 1123 } } }, { 11, 0, 0, { { 0x84, 0, 580 } } },  { 11, 0, 0, { { 0x85, 0, 581 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1447 } } }, { 11, 0, 0, { { 0x88, 0, 648 } } },
    { 11, 0, 0, { { 0x89, 0, 393 } } },  { 11, 0, 0, { { 0x8A, 0, 362 } } },  { 11, 0, 0, { { 0x8B, 0, 747 } } },
    { 11, 0, 0, { { 0x8C, 0, 2732 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 462 } } },
    { 11, 0, 0, { { 0x8F, 0, 1903 } } }, { 11, 0, 0, { { 0x90, 0, 624 } } },  { 11, 0, 0, { { 0x91, 0, 689 } } },
};
#endif

/* 0x800F7AF0 */
uint8_t g_icefieldACellZones[32] = {
    0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 3, 1, 1, 3, 3, 1, 1, 3, 1,
};

/* 0x800F7B10 */
AreaSignal g_icefieldAAreaSignals[3] = {
    { 0x50020, 0, 0 },
    { 0x290020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F7B94 */
/* Area 0 takes the first two records, area 1 the snowstorm and the ten after it. */
/* clang-format off */
EntitySpawn g_icefieldASpawns[12] = {
    /* Birdbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,             0x02, 0x2C, 0, 0, 0, { 0, 0, 0, 0 }, 2304, -880, -13568, 2048 },
    /* snowstorm overlay */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_UNIT,  SPAWN_STAGE_TYPE, 0x09, 0, 0, 0, { 1, 0, 0, 0 },    0,    0,      0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR,             0x02, 0x37, 0, 0, 0, { 0, 0, 0, 0 }, 4608, -864,   2560, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR,             0x02, 0x37, 0, 1, 0, { 0, 0, 0, 0 }, 4608, -864,   2560, 2048 },
    { ENTITY_ACTIVE,                  4, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -256,    0,    768,    0 },
    { ENTITY_ACTIVE,                  5, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 1, 0, { 0, 0, 0, 0 }, -256,    0,    768, 2048 },
    { ENTITY_ACTIVE,                  6, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -768,    0,   2304,    0 },
    { ENTITY_ACTIVE,                  7, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 2, 0, { 0, 0, 0, 0 }, -768,    0,   2304, 3072 },
    { ENTITY_ACTIVE,                  8, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 1792,    0,   2304,    0 },
    { ENTITY_ACTIVE,                  9, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 3, 0, { 0, 0, 0, 0 }, 1792,    0,   2304,    0 },
    { ENTITY_ACTIVE,                 10, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 2816,    0,    768,    0 },
    { ENTITY_ACTIVE,                 11, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x1D, 0, 4, 0, { 0, 0, 0, 0 }, 2816,    0,    768, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7C84 */
EntitySpawn g_icefieldAArea0Story1MessageTrigger[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_A_SOMETHING_UNDER_SNOW, 0, 1, 0 }, 0, -1, -7168, 0x594 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_A_HUMAN_LIFE_SIGNS, 0, 1, 0 }, 0, -1, -1024, 0x596 },
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_A_NOTHING_ON_SCANNER, 0, 1, 0 }, 0, -1, -1024, 0x597 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7CC0 */
EntitySpawn g_icefieldAArea0MessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_A_NOTHING_HAPPENING, 0, 18, 0 }, 0, -1, -7168, 0x141 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7CE8 */
EntitySpawn g_icefieldAArea0Npcs[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 },   2672, -1784, -13416, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                           1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 2192,  -880, -12864, 1024 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_a_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAActorTypes, sizeof(g_icefieldAActorTypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea0Doors, sizeof(g_icefieldAArea0Doors)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea0Entities, sizeof(g_icefieldAArea0Entities)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea0MessageTrigger, sizeof(g_icefieldAArea0MessageTrigger)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea0Npcs, sizeof(g_icefieldAArea0Npcs)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea0Story1MessageTrigger, sizeof(g_icefieldAArea0Story1MessageTrigger)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea1Doors, sizeof(g_icefieldAArea1Doors)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAArea1Entities, sizeof(g_icefieldAArea1Entities)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaCameras, sizeof(g_icefieldAAreaCameras)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaDoors, sizeof(g_icefieldAAreaDoors)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaDrawSettings, sizeof(g_icefieldAAreaDrawSettings)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaEntities, sizeof(g_icefieldAAreaEntities)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaSignals, sizeof(g_icefieldAAreaSignals)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreas0To1Sky, sizeof(g_icefieldAAreas0To1Sky)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldABackdrops, sizeof(g_icefieldABackdrops)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldABackgroundLayers, sizeof(g_icefieldABackgroundLayers)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldABirdbotSubtypes, sizeof(g_icefieldABirdbotSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldACapsuleSubtypes, sizeof(g_icefieldACapsuleSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldACellZones, sizeof(g_icefieldACellZones)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldADropshipSubtypes, sizeof(g_icefieldADropshipSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEmptyActorSubtypes, sizeof(g_icefieldAEmptyActorSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEmptyModelSubtypes, sizeof(g_icefieldAEmptyModelSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter0Members, sizeof(g_icefieldAEncounter0Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter1Members, sizeof(g_icefieldAEncounter1Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter2Members, sizeof(g_icefieldAEncounter2Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter3Members, sizeof(g_icefieldAEncounter3Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter4Members, sizeof(g_icefieldAEncounter4Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter5Members, sizeof(g_icefieldAEncounter5Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter6Members, sizeof(g_icefieldAEncounter6Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounter7Members, sizeof(g_icefieldAEncounter7Members)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounterEnemies, sizeof(g_icefieldAEncounterEnemies)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounterList, sizeof(g_icefieldAEncounterList)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounterPicks, sizeof(g_icefieldAEncounterPicks)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEncounters, sizeof(g_icefieldAEncounters)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAEventScenes, sizeof(g_icefieldAEventScenes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFlutterSubtypes, sizeof(g_icefieldAFlutterSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFogLevels, sizeof(g_icefieldAFogLevels)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation0Spots, sizeof(g_icefieldAFormation0Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation10Spots, sizeof(g_icefieldAFormation10Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation11Spots, sizeof(g_icefieldAFormation11Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation12Spots, sizeof(g_icefieldAFormation12Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation13Spots, sizeof(g_icefieldAFormation13Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation14Spots, sizeof(g_icefieldAFormation14Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation15Spots, sizeof(g_icefieldAFormation15Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation16Spots, sizeof(g_icefieldAFormation16Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation17Spots, sizeof(g_icefieldAFormation17Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation18Spots, sizeof(g_icefieldAFormation18Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation19Spots, sizeof(g_icefieldAFormation19Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation1Spots, sizeof(g_icefieldAFormation1Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation20Spots, sizeof(g_icefieldAFormation20Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation21Spots, sizeof(g_icefieldAFormation21Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation22Spots, sizeof(g_icefieldAFormation22Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation23Spots, sizeof(g_icefieldAFormation23Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation2Spots, sizeof(g_icefieldAFormation2Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation3Spots, sizeof(g_icefieldAFormation3Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation4Spots, sizeof(g_icefieldAFormation4Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation5Spots, sizeof(g_icefieldAFormation5Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation6Spots, sizeof(g_icefieldAFormation6Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation7Spots, sizeof(g_icefieldAFormation7Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation8Spots, sizeof(g_icefieldAFormation8Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormation9Spots, sizeof(g_icefieldAFormation9Spots)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormationRanges, sizeof(g_icefieldAFormationRanges)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAFormations, sizeof(g_icefieldAFormations)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAHorokkoSubtypes, sizeof(g_icefieldAHorokkoSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAJakkoSubtypes, sizeof(g_icefieldAJakkoSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAMapTileTextures, sizeof(g_icefieldAMapTileTextures)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAModelTypes, sizeof(g_icefieldAModelTypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldANoSpawnTriggers, sizeof(g_icefieldANoSpawnTriggers)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAObjectTypes, sizeof(g_icefieldAObjectTypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAOpeningAreas0To1Sky, sizeof(g_icefieldAOpeningAreas0To1Sky)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAOpeningBackdrops, sizeof(g_icefieldAOpeningBackdrops)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAPohSubtypes, sizeof(g_icefieldAPohSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldARisingSmokeSubtypes, sizeof(g_icefieldARisingSmokeSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASmallTypes, sizeof(g_icefieldASmallTypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASnowlbitSubtypes, sizeof(g_icefieldASnowlbitSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASpawnGroup0, sizeof(g_icefieldASpawnGroup0)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASpawnGroup1, sizeof(g_icefieldASpawnGroup1)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASpawnGroups, sizeof(g_icefieldASpawnGroups)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASpawnTriggers, sizeof(g_icefieldASpawnTriggers)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldASpawns, sizeof(g_icefieldASpawns)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAStageAreaEvents, sizeof(g_icefieldAStageAreaEvents)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldATownspersonSubtypes, sizeof(g_icefieldATownspersonSubtypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAUnitTypes, sizeof(g_icefieldAUnitTypes)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAVoiceClipsHigh, sizeof(g_icefieldAVoiceClipsHigh)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAActorTypes, sizeof(g_icefieldAActorTypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea0Doors, sizeof(g_icefieldAArea0Doors)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea0Entities, sizeof(g_icefieldAArea0Entities)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea0MessageTrigger, sizeof(g_icefieldAArea0MessageTrigger)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea0Npcs, sizeof(g_icefieldAArea0Npcs)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea0Story1MessageTrigger, sizeof(g_icefieldAArea0Story1MessageTrigger)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea1Doors, sizeof(g_icefieldAArea1Doors)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAArea1Entities, sizeof(g_icefieldAArea1Entities)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaCameras, sizeof(g_icefieldAAreaCameras)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaDoors, sizeof(g_icefieldAAreaDoors)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaDrawSettings, sizeof(g_icefieldAAreaDrawSettings)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaEntities, sizeof(g_icefieldAAreaEntities)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaSignals, sizeof(g_icefieldAAreaSignals)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreas0To1Sky, sizeof(g_icefieldAAreas0To1Sky)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldABackdrops, sizeof(g_icefieldABackdrops)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldABackgroundLayers, sizeof(g_icefieldABackgroundLayers)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldABirdbotSubtypes, sizeof(g_icefieldABirdbotSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldACapsuleSubtypes, sizeof(g_icefieldACapsuleSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldACellZones, sizeof(g_icefieldACellZones)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldADropshipSubtypes, sizeof(g_icefieldADropshipSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEmptyActorSubtypes, sizeof(g_icefieldAEmptyActorSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEmptyModelSubtypes, sizeof(g_icefieldAEmptyModelSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter0Members, sizeof(g_icefieldAEncounter0Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter1Members, sizeof(g_icefieldAEncounter1Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter2Members, sizeof(g_icefieldAEncounter2Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter3Members, sizeof(g_icefieldAEncounter3Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter4Members, sizeof(g_icefieldAEncounter4Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter5Members, sizeof(g_icefieldAEncounter5Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter6Members, sizeof(g_icefieldAEncounter6Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounter7Members, sizeof(g_icefieldAEncounter7Members)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounterEnemies, sizeof(g_icefieldAEncounterEnemies)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounterList, sizeof(g_icefieldAEncounterList)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounterPicks, sizeof(g_icefieldAEncounterPicks)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEncounters, sizeof(g_icefieldAEncounters)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAEventScenes, sizeof(g_icefieldAEventScenes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFlutterSubtypes, sizeof(g_icefieldAFlutterSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFogLevels, sizeof(g_icefieldAFogLevels)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation0Spots, sizeof(g_icefieldAFormation0Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation10Spots, sizeof(g_icefieldAFormation10Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation11Spots, sizeof(g_icefieldAFormation11Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation12Spots, sizeof(g_icefieldAFormation12Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation13Spots, sizeof(g_icefieldAFormation13Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation14Spots, sizeof(g_icefieldAFormation14Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation15Spots, sizeof(g_icefieldAFormation15Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation16Spots, sizeof(g_icefieldAFormation16Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation17Spots, sizeof(g_icefieldAFormation17Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation18Spots, sizeof(g_icefieldAFormation18Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation19Spots, sizeof(g_icefieldAFormation19Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation1Spots, sizeof(g_icefieldAFormation1Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation20Spots, sizeof(g_icefieldAFormation20Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation21Spots, sizeof(g_icefieldAFormation21Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation22Spots, sizeof(g_icefieldAFormation22Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation23Spots, sizeof(g_icefieldAFormation23Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation2Spots, sizeof(g_icefieldAFormation2Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation3Spots, sizeof(g_icefieldAFormation3Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation4Spots, sizeof(g_icefieldAFormation4Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation5Spots, sizeof(g_icefieldAFormation5Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation6Spots, sizeof(g_icefieldAFormation6Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation7Spots, sizeof(g_icefieldAFormation7Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation8Spots, sizeof(g_icefieldAFormation8Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormation9Spots, sizeof(g_icefieldAFormation9Spots)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormationRanges, sizeof(g_icefieldAFormationRanges)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAFormations, sizeof(g_icefieldAFormations)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAHorokkoSubtypes, sizeof(g_icefieldAHorokkoSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAJakkoSubtypes, sizeof(g_icefieldAJakkoSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAMapTileTextures, sizeof(g_icefieldAMapTileTextures)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAModelTypes, sizeof(g_icefieldAModelTypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldANoSpawnTriggers, sizeof(g_icefieldANoSpawnTriggers)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAObjectTypes, sizeof(g_icefieldAObjectTypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAOpeningAreas0To1Sky, sizeof(g_icefieldAOpeningAreas0To1Sky)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAOpeningBackdrops, sizeof(g_icefieldAOpeningBackdrops)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAPohSubtypes, sizeof(g_icefieldAPohSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldARisingSmokeSubtypes, sizeof(g_icefieldARisingSmokeSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASmallTypes, sizeof(g_icefieldASmallTypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASnowlbitSubtypes, sizeof(g_icefieldASnowlbitSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASpawnGroup0, sizeof(g_icefieldASpawnGroup0)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASpawnGroup1, sizeof(g_icefieldASpawnGroup1)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASpawnGroups, sizeof(g_icefieldASpawnGroups)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASpawnTriggers, sizeof(g_icefieldASpawnTriggers)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldASpawns, sizeof(g_icefieldASpawns)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAStageAreaEvents, sizeof(g_icefieldAStageAreaEvents)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldATownspersonSubtypes, sizeof(g_icefieldATownspersonSubtypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAUnitTypes, sizeof(g_icefieldAUnitTypes)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAVoiceClipsHigh, sizeof(g_icefieldAVoiceClipsHigh)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldAMapTileTextures, sizeof(g_icefieldAMapTileTextures)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldAMapTileTextures, sizeof(g_icefieldAMapTileTextures)},
    {0},
};
