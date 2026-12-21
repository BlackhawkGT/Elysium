#include "entity.h"
#include "entity_spawn.h"
#include "face_animation.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "position_spot.h"
#include "scene_script.h"
#include "stage_1c_event_data.h"
#include "stage_1c_spawns.h"
#include "state_tables.h"

void Stage1CEvent_LoadVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void Stage1CEvent_ChangeStageAndFinish(EventScene *scene);

/* 0x800F6290 */
EventSceneStepFunc g_stage1CEventSteps[] = {
    Stage1CEvent_LoadVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    Stage1CEvent_ChangeStageAndFinish,
};

extern EntitySpawn g_stage1CEventPart0WeatherParticles[];
extern EntitySpawn g_stage1CEventPart0CutsceneLightEffect[];
extern EntitySpawn g_stage1CEventPart0Cue2SulphurBottomShip[];
extern EntitySpawn g_stage1CEventPart0Cue3SulphurBottomShip[];
extern EntitySpawn g_stage1CEventPart1Barrell[];
extern EntitySpawn g_stage1CEventPart1Bluecher[];
extern EntitySpawn g_stage1CEventPart2Klaymoor[];
extern EntitySpawn g_stage1CEventPart2Glyde[];
extern EntitySpawn g_stage1CEventPart2Cue0Tron[];
extern EntitySpawn g_stage1CEventPart2Cue0Teisel[];
extern EntitySpawn g_stage1CEventPart2Cue1Tron[];
extern EntitySpawn g_stage1CEventPart2Cue1Teisel[];
extern EntitySpawn g_stage1CEventPart2WeatherParticles[];
extern EntitySpawn g_stage1CEventPart2AfterForbiddenIslandProps[];
extern EntitySpawn g_stage1CEventPart2Cue2PaletteFade;
extern EntitySpawn g_stage1CEventWeatherParticles[];
extern EntitySpawn g_stage1CEventPart3AfterForbiddenIslandProps[];
extern EntitySpawn g_stage1CEventPart3PaletteFade;
extern EntitySpawn g_stage1CEventPart4Cue2Sera[];
extern EntitySpawn g_stage1CEventPart4GeetzHumanForm[];
extern EntitySpawn g_stage1CEventPart4Cue3Sera[];
extern EntitySpawn g_stage1CEventPart4Cue4Sera[];
extern EntitySpawn g_stage1CEventPart4Cue7Sera[];
extern EntitySpawn g_stage1CEventPart5WeatherParticles[];
extern EntitySpawn g_stage1CEventPart5Cue0Yuna[];
extern EntitySpawn g_stage1CEventPart5Cue0GatzHumanForm[];
extern EntitySpawn g_stage1CEventPart5Cue0YunaBody[];
extern EntitySpawn g_stage1CEventPart5Cue1Yuna[];
extern EntitySpawn g_stage1CEventPart5Cue1GatzHumanForm[];
extern EntitySpawn g_stage1CEventPart5Cue1YunaBody[];
extern EntitySpawn g_stage1CEventPart5Cue2Yuna[];
extern EntitySpawn g_stage1CEventPart5Cue2GatzHumanForm[];
extern EntitySpawn g_stage1CEventPart5Cue2YunaBody[];
extern EntitySpawn g_stage1CEventPart5Cue3Yuna[];
extern EntitySpawn g_stage1CEventPart5Gatz[];
extern EntitySpawn g_stage1CEventPart6WeatherParticles[];
extern EntitySpawn g_stage1CEventPart6Cue0Sera[];
extern EntitySpawn g_stage1CEventPart6Cue0GeetzHumanForm[];
extern EntitySpawn g_stage1CEventPart6Cue1Sera[];
extern EntitySpawn g_stage1CEventPart6Cue1GeetzHumanForm[];
extern EntitySpawn g_stage1CEventPart6Cue1SulphurBottomShip[];
extern EntitySpawn g_stage1CEventPart6Cue3SulphurBottomShip;
extern EntitySpawn g_stage1CEventPart7SeraOnSulphurBottom[];
extern EntitySpawn g_stage1CEventPart7SeraRoomChair[];
extern EntitySpawn g_stage1CEventPart7GeetzHumanForm[];
extern EntitySpawn g_stage1CEventPart7Cue2Barrell[];
extern EntitySpawn g_stage1CEventPart7Cue2Bluecher[];
extern EntitySpawn g_stage1CEventPart7Cue4Barrell[];
extern EntitySpawn g_stage1CEventPart7Cue4Bluecher[];
extern EntitySpawn g_stage1CEventPart7Cue6Barrell[];
extern EntitySpawn g_stage1CEventPart7Cue6Bluecher[];
extern EntitySpawn g_stage1CEventPart7Cue7Barrell[];
extern EntitySpawn g_stage1CEventPart7Cue7Bluecher[];
extern EntitySpawn g_stage1CEventPart7Cue7SulphurBottomSailor1[];
extern EntitySpawn g_stage1CEventPart7Cue7SulphurBottomSailor2[];
extern EntitySpawn g_stage1CEventPart7CutsceneLightEffect;
extern EntitySpawn g_stage1CEventPart8Cue0Tron[];
extern EntitySpawn g_stage1CEventPart8Cue0Teisel[];
extern EntitySpawn g_stage1CEventPart8SulphurBottomVent[];
extern EntitySpawn g_stage1CEventPart8Cue0Klaymoor[];
extern EntitySpawn g_stage1CEventPart8Cue0Glyde[];
extern EntitySpawn g_stage1CEventPart8Cue1Teisel[];
extern EntitySpawn g_stage1CEventPart8Cue1Klaymoor[];
extern EntitySpawn g_stage1CEventPart8Cue1Glyde[];
extern EntitySpawn g_stage1CEventPart8Cue2Tron[];
extern EntitySpawn g_stage1CEventPart8Cue2Teisel[];
extern EntitySpawn g_stage1CEventPart8Cue4Klaymoor[];
extern EntitySpawn g_stage1CEventPart8Cue4Glyde[];
extern EntitySpawn g_stage1CEventPart8Cue4Tron[];
extern EntitySpawn g_stage1CEventPart8Cue4Teisel[];
extern EntitySpawn g_stage1CEventPart9Barrell[];
extern EntitySpawn g_stage1CEventPart9Cue0Bluecher[];
extern EntitySpawn g_stage1CEventPart9Cue1Bluecher[];
extern EntitySpawn g_stage1CEventPart9SulphurBottomSailor[];
extern EntitySpawn g_stage1CEventPart9Cue2Bluecher[];

/* 0x800F52A4 */
SceneWord g_stage1CEventCameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_PLACE_PLAYER(1755, -594, 4702, 1894),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(1649, -698, 4775),
    SCENE_CAMERA_ANGLE(1398, 3884, 0),
    SCENE_SPAWN(g_stage1CEventPart0WeatherParticles),

    SCENE_AT_CUE(0, 64),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(1836, -808, 4871),
    SCENE_CAMERA_ANGLE(2278, 460, -16),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 90, 1836, -880, 4871),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 90, 2278, 460, -16),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(g_stage1CEventPart0CutsceneLightEffect),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(1501, -688, 4530),
    SCENE_CAMERA_ANGLE(550, 3948, 0),

    SCENE_AT_CUE(2, 50),
    SCENE_SPAWN(g_stage1CEventPart0Cue2SulphurBottomShip),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 50, 1501, -1776, 4530),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 50, 550, 3836, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart0Cue2SulphurBottomShip),
    SCENE_REMOVE(g_stage1CEventPart0CutsceneLightEffect),
    SCENE_SPAWN(g_stage1CEventPart0Cue3SulphurBottomShip),
    SCENE_FOCUS_AT(53, -2048, -116),
    SCENE_CAMERA_ANGLE(3760, 0, 128),

    SCENE_AT_PART(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart0WeatherParticles),
    SCENE_REMOVE(g_stage1CEventPart0Cue3SulphurBottomShip),
    SCENE_SPAWN(g_stage1CEventPart1Barrell),
    SCENE_SPAWN(g_stage1CEventPart1Bluecher),
    SCENE_FOCUS_AT(0, -416, 1543),
    SCENE_CAMERA_ANGLE(0, 0, 128),

    SCENE_AT_PART(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart1Barrell),
    SCENE_REMOVE(g_stage1CEventPart1Bluecher),
    SCENE_SPAWN(g_stage1CEventPart2Klaymoor),
    SCENE_SPAWN(g_stage1CEventPart2Glyde),
    SCENE_SPAWN(g_stage1CEventPart2Cue0Tron),
    SCENE_SPAWN(g_stage1CEventPart2Cue0Teisel),
    SCENE_FOCUS_AT(0, -224, 168),
    SCENE_CAMERA_ANGLE(2048, 3904, 0),

    SCENE_AT_CUE(0, 60),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 90, 26, 59, 373),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 90, 2016, 3774, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage1CEventPart2Klaymoor),
    SCENE_REMOVE(g_stage1CEventPart2Glyde),
    SCENE_REMOVE(g_stage1CEventPart2Cue0Tron),
    SCENE_REMOVE(g_stage1CEventPart2Cue0Teisel),
    SCENE_SPAWN(g_stage1CEventPart2Cue1Tron),
    SCENE_SPAWN(g_stage1CEventPart2Cue1Teisel),
    SCENE_FOCUS_AT(-113, -99, 257),
    SCENE_CAMERA_ANGLE(1520, 0, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage1CEventPart2Cue1Tron),
    SCENE_REMOVE(g_stage1CEventPart2Cue1Teisel),
    SCENE_SPAWN(g_stage1CEventPart2WeatherParticles),
    SCENE_SPAWN(g_stage1CEventPart2AfterForbiddenIslandProps),
    SCENE_SPAWN(&g_stage1CEventPart2Cue2PaletteFade),
    SCENE_FOCUS_AT(2488, -4480, 5897),
    SCENE_CAMERA_ANGLE(2832, 608, 0),

    SCENE_AT_PART(3, 0),
    SCENE_REMOVE(g_stage1CEventPart2WeatherParticles),
    SCENE_REMOVE(g_stage1CEventPart2AfterForbiddenIslandProps),
    SCENE_REMOVE(&g_stage1CEventPart2Cue2PaletteFade),
    SCENE_SPAWN(g_stage1CEventWeatherParticles),
    SCENE_SPAWN(g_stage1CEventPart3AfterForbiddenIslandProps),
    SCENE_SPAWN(&g_stage1CEventPart3PaletteFade),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(820, -688, 6072),
    SCENE_CAMERA_ANGLE(2224, 0, 0),

    SCENE_AT_CUE(0, 30),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 30, 820, -688, 6072),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 30, 2224, -320, -160),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(1468, -448, 6684),
    SCENE_CAMERA_ANGLE(2352, 3857, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage1CEventPart2Glyde),
    SCENE_REMOVE(g_stage1CEventPart2Cue0Tron),
    SCENE_FOCUS_AT(539, -721, 5394),
    SCENE_CAMERA_ANGLE(3872, 229, 0),

    SCENE_AT_PART(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(983, -773, 5938),
    SCENE_CAMERA_ANGLE(2464, 3973, 0),

    SCENE_AT_CUE(0, 60),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 40, 983, -626, 5938),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 40, 2464, 3941, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(703, -1100, 5415),
    SCENE_CAMERA_ANGLE(2324, 3989, -352),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(&g_stage1CEventPart4Entities.sera),
    SCENE_REMOVE(&g_stage1CEventPart4Entities.geetzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart4Cue2Sera),
    SCENE_SPAWN(g_stage1CEventPart4GeetzHumanForm),
    SCENE_FOCUS_AT(744, -626, 5735),
    SCENE_CAMERA_ANGLE(2384, 4053, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart4GeetzHumanForm),
    SCENE_REMOVE(g_stage1CEventPart4Cue2Sera),
    SCENE_SPAWN(g_stage1CEventPart4Cue3Sera),
    SCENE_FOCUS_AT(477, -961, 4946),
    SCENE_CAMERA_ANGLE(2457, 3957, 151),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage1CEventPart4Cue3Sera),
    SCENE_SPAWN(g_stage1CEventPart4Cue4Sera),
    SCENE_FOCUS_AT(687, -772, 5031),
    SCENE_CAMERA_ANGLE(2969, 3893, 0),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(717, -517, 5052),
    SCENE_CAMERA_ANGLE(2857, 165, -112),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(727, -520, 4801),
    SCENE_CAMERA_ANGLE(3689, 3985, 32),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart4Cue4Sera),
    SCENE_SPAWN(g_stage1CEventPart4Cue7Sera),
    SCENE_FOCUS_AT(495, -1072, 4967),
    SCENE_CAMERA_ANGLE(2718, 4008, 112),

    SCENE_AT_PART(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage1CEventWeatherParticles),
    SCENE_REMOVE(g_stage1CEventPart4Cue7Sera),
    SCENE_SPAWN(g_stage1CEventPart5WeatherParticles),
    SCENE_SPAWN(g_stage1CEventPart5Cue0Yuna),
    SCENE_SPAWN(g_stage1CEventPart5Cue0GatzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart5Cue0YunaBody),
    SCENE_FOCUS_AT(7374, -815, 4130),
    SCENE_CAMERA_ANGLE(3008, 41, 240),

    SCENE_AT_CUE(0, 50),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 90, 2609, -2129, 3396),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 90, 3008, -144, 240),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(1446, -2557, 2873),
    SCENE_CAMERA_ANGLE(2544, 3952, 240),
    SCENE_REMOVE(g_stage1CEventPart5Cue0Yuna),
    SCENE_REMOVE(g_stage1CEventPart5Cue0GatzHumanForm),
    SCENE_REMOVE(g_stage1CEventPart5Cue0YunaBody),
    SCENE_SPAWN(g_stage1CEventPart5Cue1Yuna),
    SCENE_SPAWN(g_stage1CEventPart5Cue1GatzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart5Cue1YunaBody),

    SCENE_AT_CUE(1, 238),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(1232, -2560, 2707),
    SCENE_CAMERA_ANGLE(2557, 4061, 252),

    SCENE_AT_CUE(1, 500),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(1446, -2557, 2873),
    SCENE_CAMERA_ANGLE(2544, 3952, 240),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage1CEventPart5Cue1Yuna),
    SCENE_REMOVE(g_stage1CEventPart5Cue1GatzHumanForm),
    SCENE_REMOVE(g_stage1CEventPart5Cue1YunaBody),
    SCENE_SPAWN(g_stage1CEventPart5Cue2Yuna),
    SCENE_SPAWN(g_stage1CEventPart5Cue2GatzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart5Cue2YunaBody),
    SCENE_FOCUS_AT(2609, -2129, 3396),
    SCENE_CAMERA_ANGLE(3008, -144, 240),

    SCENE_AT_CUE(3, 0),
    SCENE_REMOVE(g_stage1CEventPart5Cue2Yuna),
    SCENE_REMOVE(g_stage1CEventPart5Cue2GatzHumanForm),
    SCENE_REMOVE(g_stage1CEventPart5Cue2YunaBody),
    SCENE_SPAWN(g_stage1CEventPart5Cue3Yuna),
    SCENE_SPAWN(g_stage1CEventPart5Gatz),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 50, 6060, -1521, 4792),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 50, 3392, -112, 240),

    SCENE_AT_PART(6, 0),
    SCENE_MAP_SCALE(1),
    SCENE_REMOVE(g_stage1CEventPart5WeatherParticles),
    SCENE_REMOVE(g_stage1CEventPart5Cue3Yuna),
    SCENE_REMOVE(g_stage1CEventPart5Gatz),
    SCENE_SPAWN(g_stage1CEventPart6WeatherParticles),
    SCENE_SPAWN(g_stage1CEventPart6Cue0Sera),
    SCENE_SPAWN(g_stage1CEventPart6Cue0GeetzHumanForm),
    SCENE_FOCUS_AT(501, -598, 5180),
    SCENE_CAMERA_ANGLE(2048, 4060, -96),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(0),
    SCENE_REMOVE(g_stage1CEventPart6Cue0Sera),
    SCENE_REMOVE(g_stage1CEventPart6Cue0GeetzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart6Cue1Sera),
    SCENE_SPAWN(g_stage1CEventPart6Cue1GeetzHumanForm),
    SCENE_FOCUS_AT(219, -494, 4595),
    SCENE_CAMERA_ANGLE(336, -171, 0),

    SCENE_AT_CUE(1, 250),
    SCENE_SPAWN(g_stage1CEventPart6Cue1SulphurBottomShip),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 90, 1055, -2807, 5715),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 90, 448, -27, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_stage1CEventPart6Cue1Sera),
    SCENE_REMOVE(g_stage1CEventPart6Cue1GeetzHumanForm),
    SCENE_REMOVE(g_stage1CEventPart6Cue1SulphurBottomShip),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(&g_stage1CEventPart6Cue3SulphurBottomShip),
    SCENE_FOCUS_AT(224, 23, -248),
    SCENE_CAMERA_ANGLE(3072, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 120, 224, 23, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 120, 3072, 0, 0),

    SCENE_AT_PART(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-71, -176, 66),
    SCENE_CAMERA_ANGLE(2880, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(&g_stage1CEventPart7Entities.tron),
    SCENE_REMOVE(&g_stage1CEventPart7Entities.teisel),
    SCENE_SPAWN(g_stage1CEventPart7SeraOnSulphurBottom),
    SCENE_SPAWN(g_stage1CEventPart7SeraRoomChair),
    SCENE_SPAWN(g_stage1CEventPart7GeetzHumanForm),
    SCENE_FOCUS_AT(-431, -26, -88),
    SCENE_CAMERA_ANGLE(3248, 0, 0),

    SCENE_AT_CUE(1, 30),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 60, -431, -121, -88),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 60, 3248, 0, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage1CEventPart7Cue2Barrell),
    SCENE_SPAWN(g_stage1CEventPart7Cue2Bluecher),
    SCENE_FOCUS_AT(-126, -215, -31),
    SCENE_CAMERA_ANGLE(3113, 138, 8),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart7Cue2Barrell),
    SCENE_REMOVE(g_stage1CEventPart7Cue2Bluecher),
    SCENE_FOCUS_AT(-382, -67, -134),
    SCENE_CAMERA_ANGLE(3482, 3928, -18),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(2),
    SCENE_SPAWN(g_stage1CEventPart7Cue4Barrell),
    SCENE_SPAWN(g_stage1CEventPart7Cue4Bluecher),
    SCENE_FOCUS_AT(-495, -154, -141),
    SCENE_CAMERA_ANGLE(576, 4027, 0),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart7Cue4Barrell),
    SCENE_REMOVE(g_stage1CEventPart7Cue4Bluecher),
    SCENE_FOCUS_AT(-382, -67, -134),
    SCENE_CAMERA_ANGLE(3482, 3928, -18),

    SCENE_AT_CUE(5, 314),
    SCENE_FOCUS_AT(-492, -159, 4),
    SCENE_CAMERA_ANGLE(3286, 4072, 18),

    SCENE_AT_CUE(6, 0),
    SCENE_MAP_SCALE(2),
    SCENE_REMOVE(g_stage1CEventPart7SeraOnSulphurBottom),
    SCENE_REMOVE(g_stage1CEventPart7SeraRoomChair),
    SCENE_REMOVE(g_stage1CEventPart7GeetzHumanForm),
    SCENE_SPAWN(g_stage1CEventPart7Cue6Barrell),
    SCENE_SPAWN(g_stage1CEventPart7Cue6Bluecher),
    SCENE_FOCUS_AT(-484, -176, -125),
    SCENE_CAMERA_ANGLE(560, 0, 0),

    SCENE_AT_CUE(7, 0),
    SCENE_MAP_SCALE(2),
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_REMOVE(g_stage1CEventPart7Cue6Barrell),
    SCENE_REMOVE(g_stage1CEventPart7Cue6Bluecher),
    SCENE_SPAWN(g_stage1CEventPart7Cue7Barrell),
    SCENE_SPAWN(g_stage1CEventPart7Cue7Bluecher),
    SCENE_SPAWN(g_stage1CEventPart7Cue7SulphurBottomSailor1),
    SCENE_SPAWN(g_stage1CEventPart7Cue7SulphurBottomSailor2),
    SCENE_FOCUS_ON_ENTITY(12, 0, -166, 0),
    SCENE_CAMERA_ANGLE(288, 0, 384),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 60, 60, -166, 0),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 60, 288, 0, 384),

    SCENE_AT_CUE(7, 90),
    SCENE_SPAWN(&g_stage1CEventPart7CutsceneLightEffect),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(436, -166, -232),
    SCENE_CAMERA_ANGLE(288, 0, 384),

    SCENE_AT_PART(8, 0),
    SCENE_REMOVE(g_stage1CEventPart7Cue7Barrell),
    SCENE_REMOVE(g_stage1CEventPart7Cue7Bluecher),
    SCENE_REMOVE(g_stage1CEventPart7Cue7SulphurBottomSailor1),
    SCENE_REMOVE(g_stage1CEventPart7Cue7SulphurBottomSailor2),
    SCENE_SPAWN(g_stage1CEventPart8Cue0Tron),
    SCENE_SPAWN(g_stage1CEventPart8Cue0Teisel),
    SCENE_SPAWN(g_stage1CEventPart8SulphurBottomVent),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-99, -176, 56),
    SCENE_CAMERA_ANGLE(2880, 0, 0),

    SCENE_AT_CUE(0, 136),
    SCENE_SPAWN(g_stage1CEventPart8Cue0Klaymoor),
    SCENE_SPAWN(g_stage1CEventPart8Cue0Glyde),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 6, -99, -176, 136),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 6, 2880, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage1CEventPart8Cue0Tron),
    SCENE_REMOVE(g_stage1CEventPart8Cue0Teisel),
    SCENE_REMOVE(g_stage1CEventPart8SulphurBottomVent),
    SCENE_REMOVE(g_stage1CEventPart8Cue0Klaymoor),
    SCENE_REMOVE(g_stage1CEventPart8Cue0Glyde),
    SCENE_SPAWN(g_stage1CEventPart8Cue1Teisel),
    SCENE_SPAWN(g_stage1CEventPart8Cue1Klaymoor),
    SCENE_SPAWN(g_stage1CEventPart8Cue1Glyde),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-446, -102, 46),
    SCENE_CAMERA_ANGLE(1209, 3964, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_stage1CEventPart8Cue1Teisel),
    SCENE_REMOVE(g_stage1CEventPart8Cue1Klaymoor),
    SCENE_REMOVE(g_stage1CEventPart8Cue1Glyde),
    SCENE_SPAWN(g_stage1CEventPart8Cue2Tron),
    SCENE_SPAWN(g_stage1CEventPart8Cue2Teisel),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-81, -144, 59),
    SCENE_CAMERA_ANGLE(2880, 0, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_REMOVE(g_stage1CEventPart8Cue2Tron),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-89, -208, 30),
    SCENE_CAMERA_ANGLE(3072, 0, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_REMOVE(g_stage1CEventPart8Cue2Teisel),
    SCENE_SPAWN(g_stage1CEventPart8Cue4Klaymoor),
    SCENE_SPAWN(g_stage1CEventPart8Cue4Glyde),
    SCENE_SPAWN(g_stage1CEventPart8Cue4Tron),
    SCENE_SPAWN(g_stage1CEventPart8Cue4Teisel),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(600, -208, -18),
    SCENE_CAMERA_ANGLE(3072, 0, 0),

    SCENE_AT_CUE(4, 150),
    SCENE_REMOVE(g_stage1CEventPart8Cue4Klaymoor),
    SCENE_REMOVE(g_stage1CEventPart8Cue4Glyde),

    SCENE_AT_PART(9, 0),
    SCENE_REMOVE(g_stage1CEventPart8Cue4Tron),
    SCENE_REMOVE(g_stage1CEventPart8Cue4Teisel),
    SCENE_SPAWN(g_stage1CEventPart9Barrell),
    SCENE_SPAWN(g_stage1CEventPart9Cue0Bluecher),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-152, -154, 18),
    SCENE_CAMERA_ANGLE(1008, 4079, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_REMOVE(g_stage1CEventPart9Barrell),
    SCENE_REMOVE(g_stage1CEventPart9Cue0Bluecher),
    SCENE_SPAWN(g_stage1CEventPart9Cue1Bluecher),
    SCENE_SPAWN(g_stage1CEventPart9SulphurBottomSailor),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-57, -188, -24),
    SCENE_CAMERA_ANGLE(1008, 4079, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_stage1CEventPart9Cue1Bluecher),
    SCENE_REMOVE(g_stage1CEventPart9SulphurBottomSailor),
    SCENE_SPAWN(g_stage1CEventPart9Barrell),
    SCENE_SPAWN(g_stage1CEventPart9Cue2Bluecher),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-152, -154, 18),
    SCENE_CAMERA_ANGLE(1008, 4079, 0),
    SCENE_END,
};

void Stage1CEvent_Part0Cue0(EventScene *scene);
void Stage1CEvent_Part0Cue1(EventScene *scene);
void Stage1CEvent_Part0Cue2(EventScene *scene);
void Stage1CEvent_Part0Cue3(EventScene *scene);
void Stage1CEvent_Part1Cue0(EventScene *scene);
void Stage1CEvent_Part2Cue0(EventScene *scene);
void Stage1CEvent_Part2Cue1(EventScene *scene);
void Stage1CEvent_Part2Cue2(EventScene *scene);
void Stage1CEvent_Part3Cue0(EventScene *scene);
void Stage1CEvent_Part3Cue1(EventScene *scene);
void Stage1CEvent_Part3Cue2(EventScene *scene);
void Stage1CEvent_Part4Cue0(EventScene *scene);
void Stage1CEvent_Part4Cue1(EventScene *scene);
void Stage1CEvent_Part4Cue2(EventScene *scene);
void Stage1CEvent_Part4Cue3(EventScene *scene);
void Stage1CEvent_Part4Cue4(EventScene *scene);
void Stage1CEvent_Part4Cue5(EventScene *scene);
void Stage1CEvent_Part4Cue6(EventScene *scene);
void Stage1CEvent_Part4Cue7(EventScene *scene);
void Stage1CEvent_Part5Cue0(EventScene *scene);
void Stage1CEvent_Part5Cue1(EventScene *scene);
void Stage1CEvent_Part5Cue2(EventScene *scene);
void Stage1CEvent_Part5Cue3(EventScene *scene);
void Stage1CEvent_Part6Cue0(EventScene *scene);
void Stage1CEvent_Part6Cue1(EventScene *scene);
void Stage1CEvent_Part6Cue2(EventScene *scene);
void Stage1CEvent_Part6Cue3(EventScene *scene);
void Stage1CEvent_Part7Cue0(EventScene *scene);
void Stage1CEvent_Part7Cue1(EventScene *scene);
void Stage1CEvent_Part7Cue2(EventScene *scene);
void Stage1CEvent_Part7Cue3(EventScene *scene);
void Stage1CEvent_Part7Cue4(EventScene *scene);
void Stage1CEvent_Part7_WaitForCueTime520(EventScene *scene);
void Stage1CEvent_Part9_WaitForCueTime520(EventScene *scene);
void Stage1CEvent_Part7Cue6(EventScene *scene);
void Stage1CEvent_Part7Cue7(EventScene *scene);
void Stage1CEvent_Part8Cue0(EventScene *scene);
void Stage1CEvent_Part8Cue1(EventScene *scene);
void Stage1CEvent_Part8Cue2(EventScene *scene);
void Stage1CEvent_Part8Cue3(EventScene *scene);
void Stage1CEvent_Part8Cue4(EventScene *scene);
void Stage1CEvent_Part9Cue1(EventScene *scene);
void Stage1CEvent_Part9Cue2(EventScene *scene);

/* 0x800F6040 */
EventStep g_stage1CEventTimeline[44] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part0Cue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part0Cue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part0Cue2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part0Cue3),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part1Cue0),
    EVENT_STEP(2, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part2Cue0),
    EVENT_STEP(2, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part2Cue1),
    EVENT_STEP(2, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part2Cue2),
    EVENT_STEP(3, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part3Cue0),
    EVENT_STEP(3, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part3Cue1),
    EVENT_STEP(3, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part3Cue2),
    EVENT_STEP(4, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue0),
    EVENT_STEP(4, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue1),
    EVENT_STEP(4, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue2),
    EVENT_STEP(4, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue3),
    EVENT_STEP(4, 4, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue4),
    EVENT_STEP(4, 5, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue5),
    EVENT_STEP(4, 6, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue6),
    EVENT_STEP(4, 7, EVENT_UNTIL_TOLD, Stage1CEvent_Part4Cue7),
    EVENT_STEP(5, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part5Cue0),
    EVENT_STEP(5, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part5Cue1),
    EVENT_STEP(5, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part5Cue2),
    EVENT_STEP(5, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part5Cue3),
    EVENT_STEP(6, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part6Cue0),
    EVENT_STEP(6, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part6Cue1),
    EVENT_STEP(6, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part6Cue2),
    EVENT_STEP(6, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part6Cue3),
    EVENT_STEP(7, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue0),
    EVENT_STEP(7, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue1),
    EVENT_STEP(7, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue2),
    EVENT_STEP(7, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue3),
    EVENT_STEP(7, 4, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue4),
    EVENT_STEP(7, 5, EVENT_UNTIL_TOLD, Stage1CEvent_Part7_WaitForCueTime520),
    EVENT_STEP(7, 6, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue6),
    EVENT_STEP(7, 7, EVENT_UNTIL_TOLD, Stage1CEvent_Part7Cue7),
    EVENT_STEP(8, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part8Cue0),
    EVENT_STEP(8, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part8Cue1),
    EVENT_STEP(8, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part8Cue2),
    EVENT_STEP(8, 3, EVENT_UNTIL_TOLD, Stage1CEvent_Part8Cue3),
    EVENT_STEP(8, 4, EVENT_UNTIL_TOLD, Stage1CEvent_Part8Cue4),
    EVENT_STEP(9, 0, EVENT_UNTIL_TOLD, Stage1CEvent_Part9_WaitForCueTime520),
    EVENT_STEP(9, 1, EVENT_UNTIL_TOLD, Stage1CEvent_Part9Cue1),
    EVENT_STEP(9, 2, EVENT_UNTIL_TOLD, Stage1CEvent_Part9Cue2),
    EVENT_END,
};

/* 0x800E7004 */
PositionSpot g_stage1CArrival = { 576, -1, -144, 1024 };

/* 0x800F4C3C */
EntitySpawn g_stage1CEventCutsceneLightEffect[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x19, 5, 1, 0, { 64, 0, 4, 2 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800F4FD4 */
Stage1CEventPart7Entities g_stage1CEventPart7Entities = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x28, 0, 1, 0, { 0, 0, 0, 0 }, -312, 0, -56, 3072 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x21, 0, 1, 0, { 0, 0, 0, 0 }, -240, -10, 33, 3216 },
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | SPAWN_LATE_UPDATE, 0x41, 0, 0, 0, { 0, 0, 0, 0 }, -248, -56, -56, 3072 },
};
/* clang-format on */

/* 0x800F623C */
FaceCue g_stage1CEventPart0Cue0EyeCues[3] = {
    { 0, 0, 0 },
    { 96, 5, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F6248 */
FaceCue g_stage1CEventPart0Cue0MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F6250 */
FaceCue g_stage1CEventPart0Cue1EyeCues[4] = {
    { 0, 0, 0 },
    { 135, 1, 0 },
    { 171, 2, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F6260 */
FaceCue g_stage1CEventPart0Cue1MouthCues[6] = {
    { 0, 4, 0 }, { 135, 1, 0 }, { 150, 4, 0 }, { 180, 1, 0 }, { 197, 4, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F6278 */
FaceCue g_stage1CEventPart3Cue2EyeCues[3] = {
    { 0, 3, 0 },
    { 120, 4, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F6284 */
FaceCue g_stage1CEventPart3Cue2MouthCues[3] = {
    { 0, 2, 0 },
    { 120, 3, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F6300 */
Stage1CEventData *g_stage1CEventProgress = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_1c_event_data[] = {
    {"DAT/ST1CT.BIN", &g_stage1CEventProgress, sizeof(g_stage1CEventProgress)},
    {0},
};
