#ifndef MML2_SCENE_DATA_H
#define MML2_SCENE_DATA_H

#include "scene_functions.h"
#include "position_spot.h"
#include "player_struct.h"
#include "player.h"
#include "struct_copies.h"
#include "event_scene.h"
#include "area_door.h"
#include "face_animation.h"
#include "entity.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "state_tables.h"
extern EntitySpawn g_raceCourseEntities[][8];
extern uint8_t g_raceCourseEntityCounts[4];
extern AreaDoorSpot g_raceCourseStarts[];
extern uint8_t g_raceTimeRollDigits[16][3];
extern uint8_t g_specialWeaponMenuSteps[8];
extern uint8_t g_specialWeaponStatusMessages[];
extern SceneWord g_calbaniaEvent24CameraScript[];
extern EventStep g_calbaniaEvent24Timeline[];
extern FaceAnimation g_calbaniaEvent24PlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent24PlayerMouthAnimations[];
extern EntitySpawn g_calbaniaEvent1EFirstTwin[1];
extern EntitySpawn g_calbaniaEvent1ESecondTwin[1];

extern SceneWord g_calincaEvent4FCameraScript[61];
extern EventStep g_calincaEvent4FTimeline[6];
extern FaceAnimation g_calincaEvent4FPlayerEyeAnimations[];
extern FaceAnimation g_calincaEvent4FPlayerMouthAnimations[];
extern SceneWord g_saulKadaRuinsEvent2FCameraScript[];
extern EventStep g_saulKadaRuinsEvent2FTimeline[8];
extern EntitySpawn g_saulKadaRuinsEvent2FWojigairon[1];
extern EntitySpawn g_mandaRuinsEvent1AStageEntities[5];

extern EventEffectStep g_stage03EventEffectSchedule[10];
extern SceneWord g_mandaEvent1CCameraScript[];
extern EventStep g_mandaEvent1CTimeline[13];
extern FaceAnimation g_mandaEvent1CPlayerEyeAnimations[];
extern FaceAnimation g_mandaEvent1CPlayerMouthAnimations[];
extern SceneWord g_stage1CEventCameraScript[];
extern EventStep g_stage1CEventTimeline[];
extern FaceAnimation g_stage1CEventPlayerEyeAnimations[];
extern FaceAnimation g_stage1CEventPlayerMouthAnimations[];
extern EntitySpawn g_stage1CEventCutsceneLightEffect[1];
extern SceneWord g_stage54Event6FCameraScript[];
extern EventStep g_stage54Event6FTimeline[18];
extern SceneWord g_motherZoneEvent6BCameraScript[];
extern EventStep g_motherZoneEvent6BTimeline[6];
extern FaceAnimation g_motherZoneEvent6BPlayerEyeAnimations[];
extern FaceAnimation g_motherZoneEvent6BPlayerMouthAnimations[];
extern SceneWord g_calbaniaEvent1ECameraScript[37];
extern FaceAnimation g_calbaniaEvent1EPlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent1EPlayerMouthAnimations[];

extern EventStep g_calbaniaEvent1ETimeline[4];

extern SceneWord g_calbaniaEvent25Commands[];
extern EventStep g_calbaniaEvent25Timeline[];
extern FaceAnimation g_calbaniaEvent25PlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent25PlayerMouthAnimations[];
extern EntitySpawn g_saulKadaRuinsEvent2EEntities[4];
extern SceneWord g_saulKadaRuinsEvent2ECameraScript[];
extern EventStep g_saulKadaRuinsEvent2ETimeline[3];
extern uint8_t g_rollDiaryMessages[];

extern EntitySpawn g_calbaniaEvent69ShuttleFlyingAway[1];
extern SceneWord g_motherZoneEvent6CCameraScript[];
extern EventStep g_motherZoneEvent6CTimeline[];
extern FaceAnimation g_motherZoneEvent6CPlayerEyeAnimations[];
extern FaceAnimation g_motherZoneEvent6CPlayerMouthAnimations[];
extern SceneWord g_forbiddenIslandEvent28CameraScript[];
extern EventStep g_forbiddenIslandEvent28Timeline[];
extern SceneWord g_ninoEvent3ACameraScript[];
extern EventStep g_ninoEvent3ATimeline[];
extern FaceAnimation g_ninoEvent3APlayerEyeAnimations[];
extern FaceAnimation g_ninoEvent3APlayerMouthAnimations[];
extern uint16_t g_stage02FadingQuadCorner0X;
extern int16_t g_stage02FadingQuadCorner0Y;
extern int16_t g_stage02FadingQuadCorner1X;
extern int16_t g_stage02FadingQuadCorner2X;
extern int16_t g_stage02FadingQuadCorner2Y;

extern SceneWord g_saulKadaEvent5CCameraScript[];
extern EventStep g_saulKadaEvent5CTimeline[7];
extern SceneWord g_mandaRuinsEvent1ACameraScript[];
extern EventStep g_mandaRuinsEvent1ATimeline[8];
extern SceneWord g_forbiddenIslandEvent2ACameraScript[];
extern EventStep g_forbiddenIslandEvent2ATimeline[5];
extern SceneWord g_saulKadaRuinsEvent42CameraScript[];
extern EventStep g_saulKadaRuinsEvent42Timeline[7];
extern FaceAnimation g_saulKadaRuinsEvent42PlayerEyeAnimations[];
extern FaceAnimation g_saulKadaRuinsEvent42PlayerMouthAnimations[];
extern EntitySpawn g_calbaniaEvent25GlydeDracheAceDescending;

typedef struct Stage53BurstVelocity {
    short x;
    short y;
    short z;
    short heading;
} Stage53BurstVelocity;
extern int16_t g_stage53Event62BurstSpots[3][4];
extern Stage53BurstVelocity g_stage53Event62BurstVelocities[4];

extern SceneWord g_mandaEvent1BCameraScript[];
extern EventStep g_mandaEvent1BTimeline[];
extern FaceAnimation g_mandaEvent1BPlayerEyeAnimations[];
extern FaceAnimation g_mandaEvent1BPlayerMouthAnimations[];
extern SceneWord g_calbaniaEvent21Commands[];
extern EventStep g_calbaniaEvent21Timeline[5];
extern FaceAnimation g_calbaniaEvent21PlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent21PlayerMouthAnimations[];
extern SceneWord g_mandaRuinsEvent0FCameraScript[];
extern EventStep g_mandaRuinsEvent0FTimeline[7];
extern SceneWord g_saulKadaRuinsEvent46CameraScript[];
extern EventStep g_saulKadaRuinsEvent46Timeline[5];
extern EntitySpawn g_saulKadaRuinsEvent2FEntities[3];
extern EntitySpawn g_saulKadaRuinsEvent2FMessageTrigger[1];

typedef struct ScheduledSpawn {
    int16_t frame;
    uint8_t variant;
    uint8_t pad;
    union {
        struct {
            int16_t x;
            int16_t y;
            int16_t z;
            uint16_t value;
        } values;
        PositionSpot position;
    } placement;
} ScheduledSpawn;

typedef struct OpeningCrowdPlacement {
    int32_t variant;
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t heading;
} OpeningCrowdPlacement;
extern ScheduledSpawn g_stage02EventMapPiecesSchedule[13];
extern OpeningCrowdPlacement g_stage02EventOpeningCrowdPlacements[15];

extern FaceCue g_sulphurBottomDeckEvent59Part0Cue1EyeCues[4];
extern FaceCue g_sulphurBottomDeckEvent59Part0Cue1MouthCues[5];
extern SceneWord g_calbaniaEvent26CardKeyCameraScript[];
extern SceneWord g_calbaniaEvent26NoCardKeyCameraScript[];
extern EventStep g_calbaniaEvent26Timeline[2];
extern EntitySpawn g_stage52EventScreenWave[1];
extern EntitySpawn g_quizHosts[3];

extern EntitySpawn g_ninoRuinsEvent5FMidosus[3];
extern EntitySpawn g_ninoRuinsEvent5FUnderwaterMidosus[3];
extern SceneWord g_ninoEvent34CameraScript[];
extern EventStep g_ninoEvent34Timeline[4];
extern FaceAnimation g_ninoEvent34PlayerEyeAnimations[];
extern FaceAnimation g_ninoEvent34PlayerMouthAnimations[];

extern SceneWord g_stage3AEventCameraScript[];
extern EventStep g_stage3AEventTimeline[];
extern FaceAnimation g_stage3AEventPlayerEyeAnimations[];
extern FaceAnimation g_stage3AEventPlayerMouthAnimations[];
extern SceneWord g_stage53Event60CameraScript[];
extern EventStep g_stage53Event60Timeline[10];
extern SceneWord g_stage53Event61CameraScript[];
extern EventStep g_stage53Event61Timeline[4];
extern SceneWord g_staffRollCameraScript[];
extern EventStep g_staffRollTimeline[2];
extern EntitySpawn g_quizEndResidents[3];
extern EntitySpawn g_mandaEvent2BReturnPlayerAndFinishSpawn;

extern EntitySpawn g_saulKadaRuinsEvent41Entities[2];
extern EntitySpawn g_saulKadaRuinsEvent41PaletteFades[3];
extern EntitySpawn g_motherZoneEvent75Entity[1];
extern SceneWord g_calincaRuinsEvent48Area9CameraScript[];
extern EventStep g_calincaRuinsEvent48Area9Timeline[2];
extern SceneWord g_calincaRuinsEvent48Area7CameraScript[];
extern EventStep g_calincaRuinsEvent48Area7Timeline[2];
typedef struct RaceCheckpointBoundary {
    unsigned kind;
    int limit;
} RaceCheckpointBoundary;
extern RaceCheckpointBoundary g_raceCheckpoints[];
extern uint8_t g_encounterStepThresholds[8];
extern uint32_t g_encounterChances[8];
typedef union EncounterOffset {
    int32_t word;
    uint16_t lowHalf;
} EncounterOffset;
typedef struct EncounterOffsets {
    EncounterOffset x, y, z;
} EncounterOffsets;
#define g_encounterOffsets (*(EncounterOffsets *)FAST_MEMORY(0x1F800160))

extern int16_t g_calbaniaEvent22StageModelCount;
extern Model *g_calbaniaEvent22StageModels[];
extern SceneWord g_sulphurBottomDeckEvent59CameraScript[];
extern EventStep g_sulphurBottomDeckEvent59Timeline[29];
extern FaceAnimation g_sulphurBottomDeckEvent59PlayerEyeAnimations[];
extern FaceAnimation g_sulphurBottomDeckEvent59PlayerMouthAnimations[];
extern EntitySpawn g_sulphurBottomDeckEvent59Jakko[1];
typedef struct TransitionSpot {
    int16_t v[4];
} TransitionSpot;

extern SceneWord g_ninoEvent39CameraScript[];
extern EventStep g_ninoEvent39Timeline[7];
extern FaceAnimation g_ninoEvent39PlayerEyeAnimations[];
extern FaceAnimation g_ninoEvent39PlayerMouthAnimations[];
/* The first and last special map cell kind of each course. */
extern uint8_t g_raceSpecialCellKinds[4][2];
typedef struct ModelSpot {
    int16_t x, y, z;
    int16_t angle; /* bits 0-11 are the angle and bit 15 is the model variant */
} ModelSpot;
extern ModelSpot g_stage3AExplosionSpots[];
extern AreaDoor *g_areaDoors;
extern SceneWord *g_eventScene14Timelines[4];
extern EventStep g_eventScene14SharedTimeline[];

extern SceneWord g_calincaEvent27Area0CameraScript[];
extern SceneWord g_calincaEvent27Area1CameraScript[];
extern EventStep g_calincaEvent27Timeline[];
typedef struct CalincaEvent27Doors {
    EntitySpawn halves[2];
} CalincaEvent27Doors;
extern CalincaEvent27Doors g_calincaEvent27Area0Doors;
extern CalincaEvent27Doors g_calincaEvent27Area1Doors;

extern FaceAnimation g_calincaEvent73PlayerEyeAnimations[];
extern FaceAnimation g_calincaEvent73PlayerMouthAnimations[];

extern EntitySpawn g_stage52EventGlowOnEntity[1];
extern EntitySpawn g_stage52EventTrailingRibbon[1];
extern EntitySpawn g_stage52EventPulsingGlowDisk[1];

extern SceneWord g_saulKadaEvent5ECameraScript[];
extern EventStep g_saulKadaEvent5ETimeline[4];
extern FaceAnimation g_calbaniaEvent1FPlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent1FPlayerMouthAnimations[];

typedef struct NinoEvent3BSpawnTiming {
    int16_t interval;
    int16_t _02;
    int16_t countdown;
    signed char unit;
} NinoEvent3BSpawnTiming;

extern EntitySpawn g_calbaniaEvent25Spawns[5];
#define g_calbaniaEvent25Shu (g_calbaniaEvent25Spawns[0])
#define g_calbaniaEvent25GlydeDracheAceHovering (g_calbaniaEvent25Spawns[4])
extern FaceAnimation g_calbaniaEvent20PlayerEyeAnimations[];
extern FaceAnimation g_calbaniaEvent20PlayerMouthAnimations[];
extern int16_t g_ninoEvent3AStreakStarts[3][4];
extern int16_t g_ninoEvent3AStreakEnds[3][4];
extern EntitySpawn g_motherZoneEvent6BSera[1];
extern EntitySpawn g_saulKadaRuinsEvent44Entities[5];
extern EntitySpawn g_saulKadaRuinsEvent44DrillBon[1];
extern EntitySpawn g_saulKadaRuinsEvent44MessageTrigger[1];
extern SceneWord g_stage53Event62CameraScript[];
extern EventStep g_stage53Event62Timeline[4];
extern int16_t g_stage53Event62SmokeSpots[3][4];
#define g_stage53Event62SmokeSpot1 (g_stage53Event62SmokeSpots[0])
#define g_stage53Event62SmokeSpot2 (g_stage53Event62SmokeSpots[1])
#define g_stage53Event62SmokeSpot3 (g_stage53Event62SmokeSpots[2])
typedef union CalbaniaEvent25EntityFacing {
    EntityBody object;
    struct {
        uint8_t _00[offsetof(EntityBody, rotation.pitch)];
        EntityFacing current;
    } facing;
} CalbaniaEvent25EntityFacing;

typedef union CalbaniaEvent25PlayerFacing {
    Player object;
    struct {
        uint8_t _00[offsetof(Player, rotation.pitch)];
        EntityFacing current;
    } facing;
} CalbaniaEvent25PlayerFacing;

extern EntitySpawn g_saulKadaEvent5CLeopordo1[1];
extern EntitySpawn g_saulKadaEvent5CLeopordo2[1];
extern EntitySpawn g_saulKadaEvent5CLeopordo3[1];
extern EntitySpawn g_saulKadaEvent5CSpawner[1];
extern EntitySpawn g_saulKadaRuinsEvent2EDrillBonBattleSetup[1];
extern EntitySpawn g_saulKadaRuinsEvent2EGustaffAndDrillBon[3];

extern int16_t g_stage53Event62BurstSpot1[4];
extern int16_t g_stage53Event62BurstSpot2[4];
extern EntitySpawn g_sulphurBottomDeckEvent59GeetzAndDrache[2];

extern EntitySpawn g_stage03EventPart1Spawns[12];
extern SwirlPoint g_stage03EventCutsceneBattleEffectSpots[4];
extern SwirlPoint g_stage03EventCutsceneBattleEffectSpotsEvery4Frames[4];
extern char *g_flutterEvent0DTimer;

typedef union Stage03BattleEffectPosition {
    PositionSpot position;
    uint32_t words[2];
} Stage03BattleEffectPosition;
extern Stage03BattleEffectPosition g_stage03EventCutsceneBattleEffectPositions[20];

typedef union Stage03BattleEffectUnit {
    Unit object;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        Stage03BattleEffectPosition position;
    } placement;
} Stage03BattleEffectUnit;

extern EntitySpawn g_forbiddenIslandEvent28ChangeAreaSpawns[2];
extern EntitySpawn g_forbiddenIslandEvent28StageEntities[1];

extern EntitySpawn g_stage3AEventGeetz[1];
extern PaddedShortVector g_stage3AEventSpotOffsets[4];

extern SceneWord *g_flutterEvent0DCameraScripts[2];
extern EventStep *g_flutterEvent0DTimelines[2];

#define g_eventSceneCameraScript (g_sceneCamera.script)

extern SceneWord g_sulphurBottomEvent64PokteCameraScript[];

extern EntitySpawn g_calincaEvent4DCue3Entity[1];

#include "door_scenes.h"
#endif
