#include "entity.h"
#include "entity_spawn.h"
#include "scene_script.h"

extern EntitySpawn g_stage03EventPart0Flutter[];
extern EntitySpawn g_stage03EventPart0TextureFrameCycler[];
extern EntitySpawn g_stage03EventPart0StillProp[];
extern EntitySpawn g_stage03EventPart0SpinningProp[];
extern EntitySpawn g_stage03EventPart0Roll[];
extern EntitySpawn g_stage03EventPart0MegaManKitchenOutfit[];
extern EntitySpawn g_stage03EventPart1Cue4Bluecher[];
extern EntitySpawn g_stage03EventPart1Cue4Barrell[];
extern EntitySpawn g_stage03EventPart1Spawns[12];
extern EntitySpawn g_stage03EventPart1Cue4Microphone1[];
extern EntitySpawn g_stage03EventPart1Cue4Microphone2[];
extern EntitySpawn g_stage03EventPart1Cue4Microphone3[];
extern EntitySpawn g_stage03EventPart1Tron[];
extern EntitySpawn g_stage03EventPart1Teisel[];
extern EntitySpawn g_stage03EventPart1Glyde[];
extern EntitySpawn g_stage03EventPart1Klaymoor[];
extern EntitySpawn g_stage03EventPart1Cue12Gatz[];
extern EntitySpawn g_stage03EventPart1Cue14SulphurBottomSailor1[];
extern EntitySpawn g_stage03EventPart1Cue14SulphurBottomSailor2[];
extern EntitySpawn g_stage03EventPart1Cue16Bluecher[];
extern EntitySpawn g_stage03EventPart1Cue16Barrell[];
extern EntitySpawn g_stage03EventPart1Cue16Microphone1[];
extern EntitySpawn g_stage03EventPart1Cue16Microphone2[];
extern EntitySpawn g_stage03EventPart1Cue16Microphone3[];
extern EntitySpawn g_stage03EventPart2Roll[];
extern EntitySpawn g_stage03EventPart2MegaManKitchenOutfit[];
extern EntitySpawn g_stage03EventPart2StillProp[];
extern EntitySpawn g_stage03EventPart2SpinningProp[];
extern EntitySpawn g_stage03EventPart2MovingProp[];
extern EntitySpawn g_stage03EventPart2TurningProp[];
extern EntitySpawn g_stage03EventPart2Flutter[];
extern EntitySpawn g_stage03EventPart2TextureFrameCycler[];

/* 0x800FDF60 */
SceneWord g_stage03EventCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(-999, -640, -3446),
    SCENE_CAMERA_ANGLE(3360, 336, 5352),
    SCENE_SPAWN(g_stage03EventPart0Flutter),
    SCENE_SPAWN(g_stage03EventPart0TextureFrameCycler),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage03EventPart0Flutter),
    SCENE_REMOVE(g_stage03EventPart0TextureFrameCycler),
    SCENE_SPAWN(g_stage03EventPart0StillProp),
    SCENE_SPAWN(g_stage03EventPart0SpinningProp),
    SCENE_SPAWN(g_stage03EventPart0Roll),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(54, -284, -114),
    SCENE_CAMERA_ANGLE(248, 3944, 288),

    SCENE_AT_CUE(1, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 38, -92, -114),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 276, 4088, 288),

    SCENE_AT_CUE(1, 150),
    SCENE_FOCUS_AT(102, -80, -162),
    SCENE_CAMERA_ANGLE(752, 248, 92),

    SCENE_AT_CUE(1, 210),
    SCENE_FOCUS_AT(0, -360, -20),
    SCENE_CAMERA_ANGLE(2536, 3608, 528),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage03EventPart0MegaManKitchenOutfit),
    SCENE_FOCUS_AT(-112, -144, -40),
    SCENE_CAMERA_ANGLE(1492, 4000, 288),

    SCENE_AT_CUE(2, 70),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-100, -156, -168),
    SCENE_CAMERA_ANGLE(1680, 56, 88),

    SCENE_AT_CUE(2, 160),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-100, -124, -194),
    SCENE_CAMERA_ANGLE(336, -88, 472),

    SCENE_AT_CUE(2, 300),
    SCENE_FOCUS_AT(-194, -124, -141),
    SCENE_CAMERA_ANGLE(560, 232, 296),

    SCENE_AT_CUE(2, 370),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(5, 0, -108, 16),
    SCENE_CAMERA_ANGLE(1336, 3872, 112),

    SCENE_AT_CUE(2, 510),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(5, -44, -68, 16),
    SCENE_CAMERA_ANGLE(468, 88, 324),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(4, 0, -80, -24),
    SCENE_CAMERA_ANGLE(756, 128, 80),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(5, -16, -124, 16),
    SCENE_CAMERA_ANGLE(308, 4072, 244),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(4, 0, -64, -32),
    SCENE_CAMERA_ANGLE(1120, 124, 112),

    SCENE_AT_CUE(5, 90),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(4, -16, -116, 0),
    SCENE_CAMERA_ANGLE(612, 24, 100),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-236, -52, -120),
    SCENE_CAMERA_ANGLE(3504, 336, 120),

    SCENE_AT_CUE(6, 60),
    SCENE_FOCUS_ON_ENTITY(4, -60, -80, -16),
    SCENE_CAMERA_ANGLE(3940, 28, 156),

    SCENE_AT_PART(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(0, 180, -152, -128),
    SCENE_CAMERA_ANGLE(-432, 3968, 440),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 300, 16, -152, -128),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 300, 432, 3968, 440),

    SCENE_AT_CUE(0, 320),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(0, -328, 1696),
    SCENE_CAMERA_ANGLE(0, 0, 1224),

    SCENE_AT_CUE(0, 330),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 130, 0, -328, 256),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 130, 0, 0, 1224),

    SCENE_AT_CUE(0, 470),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(0, -16, -184, 0),
    SCENE_CAMERA_ANGLE(264, 4080, 228),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(4, -32, -188, 0),
    SCENE_CAMERA_ANGLE(256, 3980, 176),

    SCENE_AT_CUE(1, 90),
    SCENE_FOCUS_ON_ENTITY(5, -8, -60, 0),
    SCENE_CAMERA_ANGLE(256, 4056, 128),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(20, -164, 800),
    SCENE_CAMERA_ANGLE(1632, 164, 180),

    SCENE_AT_CUE(2, 190),
    SCENE_FOCUS_AT(116, -132, 964),
    SCENE_CAMERA_ANGLE(1920, 264, 952),

    SCENE_AT_CUE(2, 640),
    SCENE_FOCUS_ON_ENTITY(4, -40, -208, 68),
    SCENE_CAMERA_ANGLE(260, 4000, 300),

    SCENE_AT_CUE(2, 680),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(4, 0, -164, 0),
    SCENE_CAMERA_ANGLE(1752, 4052, 120),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(1, 0, -156, -32),
    SCENE_CAMERA_ANGLE(280, 20, 144),

    SCENE_AT_CUE(3, 210),
    SCENE_FOCUS_ON_ENTITY(4, 16, -188, 96),
    SCENE_CAMERA_ANGLE(424, 3984, 328),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_SPAWN(g_stage03EventPart1Cue4Bluecher),
    SCENE_SPAWN(g_stage03EventPart1Cue4Barrell),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[0]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[1]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[2]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[6]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[7]),
    SCENE_SPAWN(g_stage03EventPart1Cue4Microphone1),
    SCENE_SPAWN(g_stage03EventPart1Cue4Microphone2),
    SCENE_SPAWN(g_stage03EventPart1Cue4Microphone3),
    SCENE_FOCUS_AT(-112, -156, -640),
    SCENE_CAMERA_ANGLE(160, 4024, 384),

    SCENE_AT_CUE(4, 20),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[6]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[7]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[3]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[4]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[5]),
    SCENE_FOCUS_AT(12, -148, -1472),
    SCENE_CAMERA_ANGLE(2016, 16, 1468),

    SCENE_AT_CUE(4, 25),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 20, 12, -136, -1472),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 20, 2016, -60, 128),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(0, -160, 860),
    SCENE_CAMERA_ANGLE(1276, 272, 128),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[1]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[2]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[3]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[4]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[5]),

    SCENE_AT_CUE(5, 60),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(584, -152, 800),
    SCENE_CAMERA_ANGLE(3408, 100, 384),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(0, -52, -192, 0),
    SCENE_CAMERA_ANGLE(184, 4020, 252),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[6]),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(2, 0, -140, 0),
    SCENE_CAMERA_ANGLE(592, 4032, 384),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[6]),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 200, -8, -168, 0),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 200, 32, 3948, 180),

    SCENE_AT_CUE(7, 650),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_ON_ENTITY(2, 0, -260, 0),
    SCENE_CAMERA_ANGLE(224, 4000, 1024),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[8]),

    SCENE_AT_CUE(8, 0),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[8]),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[9]),
    SCENE_FOCUS_ON_ENTITY(11, 152, -192, 0),
    SCENE_CAMERA_ANGLE(3968, -64, 448),

    SCENE_AT_CUE(8, 40),
    SCENE_SPAWN(&g_stage03EventPart1Spawns[10]),

    SCENE_AT_CUE(9, 5),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage03EventPart1Cue4Bluecher),
    SCENE_REMOVE(g_stage03EventPart1Cue4Barrell),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[9]),
    SCENE_REMOVE(&g_stage03EventPart1Spawns[10]),
    SCENE_REMOVE(g_stage03EventPart1Cue4Microphone1),
    SCENE_REMOVE(g_stage03EventPart1Cue4Microphone2),
    SCENE_REMOVE(g_stage03EventPart1Cue4Microphone3),
    SCENE_FOCUS_AT(3552, -124, 1624),
    SCENE_CAMERA_ANGLE(36, -44, 344),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 110, 3552, -348, 1624),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 110, 308, -100, 1600),

    SCENE_AT_CUE(10, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(320, 120, 376),
    SCENE_CAMERA_ANGLE(2880, 480, 2176),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 30, 580, 120, 642),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 30, 2976, 560, 3720),

    SCENE_AT_CUE(11, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage03EventPart1Tron),
    SCENE_FOCUS_AT(556, -212, -58),
    SCENE_CAMERA_ANGLE(3296, -56, 472),

    SCENE_AT_CUE(11, 60),
    SCENE_SPAWN(g_stage03EventPart1Teisel),

    SCENE_AT_CUE(11, 180),
    SCENE_SPAWN(g_stage03EventPart1Glyde),

    SCENE_AT_CUE(11, 208),
    SCENE_SPAWN(g_stage03EventPart1Klaymoor),

    SCENE_AT_CUE(12, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage03EventPart1Tron),
    SCENE_REMOVE(g_stage03EventPart1Teisel),
    SCENE_REMOVE(g_stage03EventPart1Glyde),
    SCENE_REMOVE(g_stage03EventPart1Klaymoor),
    SCENE_SPAWN(g_stage03EventPart1Cue12Gatz),
    SCENE_FOCUS_ON_ENTITY(4, 0, -176, -24),
    SCENE_CAMERA_ANGLE(3376, 3952, 1280),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 130, 3376, 3952, 496),

    SCENE_AT_CUE(13, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(4, 0, -208, -24),
    SCENE_CAMERA_ANGLE(3312, 80, 208),

    SCENE_AT_CUE(14, 0),
    SCENE_MAP_SCALE(1),
    SCENE_SPAWN(g_stage03EventPart1Cue14SulphurBottomSailor1),
    SCENE_SPAWN(g_stage03EventPart1Cue14SulphurBottomSailor2),
    SCENE_FOCUS_ON_ENTITY(5, -128, -176, 8),
    SCENE_CAMERA_ANGLE(576, 3972, 308),

    SCENE_AT_CUE(15, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage03EventPart1Cue14SulphurBottomSailor1),
    SCENE_REMOVE(g_stage03EventPart1Cue14SulphurBottomSailor2),
    SCENE_FOCUS_AT(0, -1232, -24),
    SCENE_CAMERA_ANGLE(3248, -64, 240),

    SCENE_AT_CUE(15, 100),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 22, 3392, 0, 240),

    SCENE_AT_CUE(15, 160),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_ANGLE(3392, 0, 240),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 20, 0, -1232, -512),

    SCENE_AT_CUE(15, 168),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 50, 3792, -528, 240),

    SCENE_AT_CUE(16, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage03EventPart1Cue12Gatz),
    SCENE_SPAWN(g_stage03EventPart1Cue16Bluecher),
    SCENE_SPAWN(g_stage03EventPart1Cue16Barrell),
    SCENE_SPAWN(g_stage03EventPart1Cue16Microphone1),
    SCENE_SPAWN(g_stage03EventPart1Cue16Microphone2),
    SCENE_SPAWN(g_stage03EventPart1Cue16Microphone3),
    SCENE_FOCUS_ON_ENTITY(8, 0, -80, 64),
    SCENE_CAMERA_ANGLE(3472, 4084, 300),

    SCENE_AT_CUE(16, 20),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 80, 0, -128, 64),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 80, 3472, 4084, 248),

    SCENE_AT_PART(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage03EventPart2Roll),
    SCENE_SPAWN(g_stage03EventPart2MegaManKitchenOutfit),
    SCENE_SPAWN(g_stage03EventPart2StillProp),
    SCENE_SPAWN(g_stage03EventPart2SpinningProp),
    SCENE_SPAWN(g_stage03EventPart2MovingProp),
    SCENE_SPAWN(g_stage03EventPart2TurningProp),
    SCENE_FOCUS_ON_ENTITY(0, -36, -80, 40),
    SCENE_CAMERA_ANGLE(384, 0, 208),

    SCENE_AT_CUE(0, 355),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 10, -28, -92, 56),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 10, 384, 0, 240),

    SCENE_AT_CUE(0, 420),
    SCENE_FOCUS_ON_ENTITY(1, 16, -104, 0),
    SCENE_CAMERA_ANGLE(3944, 4000, 224),

    SCENE_AT_CUE(0, 670),
    SCENE_FOCUS_ON_ENTITY(0, -32, -92, 8),
    SCENE_CAMERA_ANGLE(1100, 96, 120),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_ON_ENTITY(1, 48, -116, 16),
    SCENE_CAMERA_ANGLE(136, 52, 356),

    SCENE_AT_CUE(1, 170),
    SCENE_FOCUS_ON_ENTITY(1, -24, -148, 0),
    SCENE_CAMERA_ANGLE(3632, 0, 120),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage03EventPart2Roll),
    SCENE_REMOVE(g_stage03EventPart2MegaManKitchenOutfit),
    SCENE_REMOVE(g_stage03EventPart2StillProp),
    SCENE_REMOVE(g_stage03EventPart2SpinningProp),
    SCENE_SPAWN(g_stage03EventPart2Flutter),
    SCENE_SPAWN(g_stage03EventPart2TextureFrameCycler),
    SCENE_FOCUS_AT(128, -1216, -3840),
    SCENE_CAMERA_ANGLE(3680, -48, 4560),

    SCENE_AT_CUE(2, 80),
    SCENE_FOCUS_AT(128, -1216, -3840),
    SCENE_CAMERA_ANGLE(3680, -48, 4560),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 60, 128, -1792, -6256),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 60, 3696, -592, 4560),
    SCENE_END,
};
