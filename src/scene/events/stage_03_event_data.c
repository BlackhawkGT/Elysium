#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "stage_03_slow_motion_spawns.h"
#include "state_tables.h"

/* 0x800FEBE0 */
SwirlPoint g_stage03EventCutsceneBattleEffectSpots[4] = {
    { 3552, -864, 2432, -114, 0 },
    { 3216, -64, 2152, -114, 0 },
    { 4592, -56, 1584, -114, 0 },
    { 4240, -848, 2176, -114, 0 },
};

/* 0x800FECF4 */
Stage03BattleEffectPosition g_stage03EventCutsceneBattleEffectPositions[20] = {
    { { 3874, -779, 2414, 192 } },   { { 4344, -768, 2328, 4288 } },  { { 3608, -752, 2464, 8384 } },
    { { 4004, -610, 2020, 12480 } }, { { 4104, -524, 2298, 16576 } }, { { 3768, -500, 2122, 20672 } },
    { { 4456, -500, 2158, 24768 } }, { { 3528, -474, 2243, 28864 } }, { { 3652, -406, 2220, 32960 } },
    { { 4320, -398, 2173, 37056 } }, { { 3416, -384, 2500, 41152 } }, { { 4608, -356, 2170, 45248 } },
    { { 3848, -340, 2314, 49344 } }, { { 4080, -324, 2170, 53440 } }, { { 4168, -176, 2160, 57536 } },
    { { 3784, -172, 1968, 61632 } }, { { 4334, -157, 1954, 192 } },   { { 3560, -156, 2052, 4288 } },
    { { 4664, -152, 1984, 8384 } },  { { 3320, -144, 2312, 12480 } },
};

/* 0x800FED94 */
EntitySpawn g_stage03EventSnowstormOverlay[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 31, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x09, 0, 0, 0, { 255, 15, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FEDA8 */
EntitySpawn g_stage03EventStormLightning[1] = {
    { ENTITY_ACTIVE, 30, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x15, 0, 1, 0, { 0, 1, 0, 0 }, 1300, 400, 3600, 0 },
};

/* 0x800FEC00 */
SwirlPoint g_stage03EventCutsceneBattleEffectSpotsEvery4Frames[4] = {
    { 2240, -864, 768, -64, 0 },
    { 2560, -64, 1024, -64, 0 },
    { 2560, -56, 256, -64, 0 },
    { 2240, -848, 512, -64, 0 },
};

/* clang-format off */
/* 0x800FDBC8 */
Stage03SlowMotionEntities g_stage03SlowMotionEntities = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 180, -256, 1732, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 640, -128, 1712, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -640, -128, 1712, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0, 560, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, -248, -200, 696, 2224 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -62, -350, 1550, 3656 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -34, -350, 1518, 3352 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 42, -350, 1542, 2440 },
};
/* clang-format on */

void Stage03Event_StartTimeline(EventScene *scene);
void Stage03Event_RunSkippableTimeline(EventScene *scene);
void Stage03Event_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800FEC20 */
EventSceneStepFunc g_stage03EventSteps[] = {
    Stage03Event_StartTimeline,
    Stage03Event_RunSkippableTimeline,
    Stage03Event_FadeOutAndRestartMainFlow,
};

/* 0x800FDB50 */
EntitySpawn g_stage03EventPart0Flutter[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1536, -3840, 0 },
};

/* 0x800FDB64 */
EntitySpawn g_stage03EventPart0TextureFrameCycler[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_SMALL, 0x00, 0x05, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FDB78 */
EntitySpawn g_stage03EventPart0StillProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -328, 0, 0 },
};

/* 0x800FDB8C */
EntitySpawn g_stage03EventPart0SpinningProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, 0x08, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 0, -328, 0, 0 },
};

/* 0x800FDBA0 */
EntitySpawn g_stage03EventPart0Roll[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 102, 0, -128, 2048 },
};

/* 0x800FDBB4 */
EntitySpawn g_stage03EventPart0MegaManKitchenOutfit[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x1C, 0, 0, 0, { 0, 0, 0, 0 }, -100, 0, -360, 2048 },
};

/* 0x800FDC7C */
EntitySpawn g_stage03EventPart1Cue4Bluecher[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 0 },
};

/* 0x800FDC90 */
EntitySpawn g_stage03EventPart1Cue4Barrell[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, 256, -256, 1536, 0 },
};

/* clang-format off */
/* 0x800FDCA4 */
EntitySpawn g_stage03EventPart1Spawns[12] = {
    /* Yuna */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x2F, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 800, 2048 },
    /* reporter */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x23, 0, 0, 0, { 0, 0, 0, 0 }, 80, 0, -496, 1984 },
    /* camerawoman */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x00, 0x25, 0, 0, 0, { 0, 0, 0, 0 }, -240, 0, -440, 2112 },
    /* reporter, locked up */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x2E, 0, 0, 0, { 0, 0, 0, 0 }, 16, 0, -1472, 2344 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 120, 0, -1800, 2048 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, -120, 0, -1672, 2400 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x1D, 0, 1, 0, { 0, 0, 0, 0 }, -640, -128, 1712, 0 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 640, -128, 1712, 0 },
    /* Gatz */
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 10, SPAWN_ACTOR, 0x00, 0x3F, 0, 0, 0, { 0, 0, 0, 0 }, 4072, 384, 2480, 224 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x00, 0x1D, 0, 2, 0, { 0, 0, 0, 0 }, 1280, 0, 256, 3072 },
    /* Sulphur-Bottom sailor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x00, 0x1D, 0, 3, 0, { 0, 0, 0, 0 }, 754, 0, 798, 3072 },
    /* Gatz, flying up past the ship */
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 13, SPAWN_ACTOR, 0x00, 0x3F, 0, 1, 0, { 0, 0, 0, 0 }, 4232, 448, 2688, 1280 },
};
/* clang-format on */

/* 0x800FDD94 */
EntitySpawn g_stage03EventPart1Cue4Microphone1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -62, -350, 1550, 3656 },
};

/* 0x800FDDA8 */
EntitySpawn g_stage03EventPart1Cue4Microphone2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -34, -350, 1518, 3352 },
};

/* 0x800FDDBC */
EntitySpawn g_stage03EventPart1Cue4Microphone3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 42, -350, 1542, 2440 },
};

/* 0x800FDDD0 */
EntitySpawn g_stage03EventPart1Tron[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, 736, -56, -200, 3296 },
};

/* 0x800FDDE4 */
EntitySpawn g_stage03EventPart1Teisel[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x21, 0, 0, 0, { 0, 0, 0, 0 }, 640, -72, -176, 3296 },
};

/* 0x800FDDF8 */
EntitySpawn g_stage03EventPart1Glyde[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x1E, 0, 0, 0, { 0, 0, 0, 0 }, 632, -96, -160, 3280 },
};

/* 0x800FDE0C */
EntitySpawn g_stage03EventPart1Klaymoor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x00, 0x3C, 0, 0, 0, { 0, 0, 0, 0 }, 424, -80, -168, 3264 },
};

/* clang-format off */
/* 0x800FDE20 */
EntitySpawn g_stage03EventPart1Cue12Gatz[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 4, SPAWN_ACTOR, 0x00, 0x3F, 0, 2, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 0 },
};
/* clang-format on */

/* 0x800FDE34 */
EntitySpawn g_stage03EventPart1Cue14SulphurBottomSailor1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x00, 0x1D, 0, 4, 0, { 0, 0, 0, 0 }, 1544, 0, 496, 512 },
};

/* 0x800FDE48 */
EntitySpawn g_stage03EventPart1Cue14SulphurBottomSailor2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x1D, 0, 5, 0, { 0, 0, 0, 0 }, 1624, 0, 792, 704 },
};

/* 0x800FDE5C */
EntitySpawn g_stage03EventPart1Cue16Bluecher[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 240, -256, 1704, 3072 },
};

/* 0x800FDE70 */
EntitySpawn g_stage03EventPart1Cue16Barrell[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x1A, 0, 2, 0, { 0, 0, 0, 0 }, 316, -256, 1492, 3072 },
};

/* 0x800FDE84 */
EntitySpawn g_stage03EventPart1Cue16Microphone1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -62, -350, 1550, 3656 },
};

/* 0x800FDE98 */
EntitySpawn g_stage03EventPart1Cue16Microphone2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, -34, -350, 1518, 3352 },
};

/* 0x800FDEAC */
EntitySpawn g_stage03EventPart1Cue16Microphone3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_MODEL, 0x08, 0x34, 0, 0, 0, { 0, 0, 0, 0 }, 42, -350, 1542, 2440 },
};

/* 0x800FDEC0 */
EntitySpawn g_stage03EventPart2Roll[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -128, 0, -64, 1024 },
};

/* 0x800FDED4 */
EntitySpawn g_stage03EventPart2MegaManKitchenOutfit[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x1C, 0, 1, 0, { 0, 0, 0, 0 }, -216, 0, 8, 3840 },
};

/* 0x800FDEE8 */
EntitySpawn g_stage03EventPart2StillProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -328, 0, 0 },
};

/* 0x800FDEFC */
EntitySpawn g_stage03EventPart2SpinningProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, 0x08, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 0, -328, 0, 0 },
};

/* 0x800FDF10 */
EntitySpawn g_stage03EventPart2MovingProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, 0x08, 0x01, 0, 2, 0, { 1, 0, 0, 0 }, -236, -48, -112, 0 },
};

/* 0x800FDF24 */
EntitySpawn g_stage03EventPart2TurningProp[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_MODEL, 0x08, 0x01, 0, 3, 0, { 1, 0, 0, 0 }, -248, -48, -172, 1304 },
};

/* 0x800FDF38 */
EntitySpawn g_stage03EventPart2Flutter[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x30, 0, 1, 0, { 0, 0, 0, 0 }, 256, -1536, -3840, 0 },
};

/* 0x800FDF4C */
EntitySpawn g_stage03EventPart2TextureFrameCycler[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_SMALL, 0x00, 0x05, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
