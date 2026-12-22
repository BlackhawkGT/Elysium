#include "entity_spawn.h"
#include "player.h"
#include "position_spot.h"
#include "scene_data.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void Stage3AEvent_HideLayerAndGoToArea1(EventScene *scene);
void Stage3AEvent_GoToArea0_2(EventScene *scene);
void Stage3AEvent_GoToArea0_3(EventScene *scene);
void Stage3AEvent_GoToArea1After80(EventScene *scene);
void Stage3AEvent_StartSoundAndPlayVoice(EventScene *scene);
void Stage3AEvent_EndSound(EventScene *scene);
void Stage3AEvent_SpawnBattleEffectsAndGoToArea1(EventScene *scene);
void Stage3AEvent_ShakeAndGoToArea0(EventScene *scene);
void Stage3AEvent_MoveActorAndGoToArea2(EventScene *scene);
void Stage3AEvent_SpawnGeetzAndGoToArea0(EventScene *scene);
void Stage3AEvent_SpawnBattleEffectsAndCannonShells(EventScene *scene);
void Stage3AEvent_ExplodeAndGoToArea1(EventScene *scene);
void Stage3AEvent_GoToArea0After440(EventScene *scene);
void Stage3AEvent_RemoveEntities(EventScene *scene);
void Stage3AEvent_PlayVoiceAndGoToArea3(EventScene *scene);
void Stage3AEvent_WalkPlayerInAndTalk(EventScene *scene);
void Stage3AEvent_DoNothing(void *unused);
void Stage3AEvent_DoNothing2(void *unused);
void Stage3AEvent_DoNothing3(void *unused);
void Stage3AEvent_DoNothing4(void *unused);
void Stage3AEvent_DoNothing5(void *unused);
void Stage3AEvent_DoNothing6(void *unused);
void Stage3AEvent_DoNothing7(void *unused);
void Stage3AEvent_DoNothing8(void *unused);
void Stage3AEvent_DoNothing9(void *unused);

/* 0x800F6634 */
EventStep g_stage3AEventTimeline[26] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage3AEvent_HideLayerAndGoToArea1),
    EVENT_STEP(0, 1, 480, Stage3AEvent_DoNothing),
    EVENT_STEP(0, 2, 470, Stage3AEvent_DoNothing2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, Stage3AEvent_GoToArea0_2),
    EVENT_STEP(0, 4, 170, Stage3AEvent_DoNothing3),
    EVENT_STEP(0, 5, 50, Stage3AEvent_DoNothing4),
    EVENT_STEP(0, 6, 180, Stage3AEvent_DoNothing5),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, Stage3AEvent_GoToArea1After80),
    EVENT_STEP(0, 8, 90, Stage3AEvent_DoNothing6),
    EVENT_STEP(0, 9, 280, Stage3AEvent_DoNothing7),
    EVENT_STEP(0, 10, 220, Stage3AEvent_DoNothing8),
    EVENT_STEP(0, 11, EVENT_UNTIL_TOLD, Stage3AEvent_GoToArea0_3),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, Stage3AEvent_StartSoundAndPlayVoice),
    EVENT_STEP(1, 1, 16, Stage3AEvent_EndSound),
    EVENT_STEP(1, 2, EVENT_UNTIL_TOLD, Stage3AEvent_SpawnBattleEffectsAndGoToArea1),
    EVENT_STEP(1, 3, EVENT_UNTIL_TOLD, Stage3AEvent_ShakeAndGoToArea0),
    EVENT_STEP(1, 4, 64, Stage3AEvent_DoNothing9),
    EVENT_STEP(1, 5, EVENT_UNTIL_TOLD, Stage3AEvent_MoveActorAndGoToArea2),
    EVENT_STEP(1, 6, EVENT_UNTIL_TOLD, Stage3AEvent_SpawnGeetzAndGoToArea0),
    EVENT_STEP(1, 7, 128, Stage3AEvent_SpawnBattleEffectsAndCannonShells),
    EVENT_STEP(1, 8, EVENT_UNTIL_TOLD, Stage3AEvent_ExplodeAndGoToArea1),
    EVENT_STEP(1, 9, EVENT_UNTIL_TOLD, Stage3AEvent_GoToArea0After440),
    EVENT_STEP(1, 10, 420, Stage3AEvent_RemoveEntities),
    EVENT_STEP(1, 11, EVENT_UNTIL_TOLD, Stage3AEvent_PlayVoiceAndGoToArea3),
    EVENT_STEP(2, 0, EVENT_UNTIL_TOLD, Stage3AEvent_WalkPlayerInAndTalk),
    EVENT_END,
};

/* 0x800F6818 */
PositionSpot g_stage3ACue7CutsceneBattleEffectSpots[8] = {
    { -256, -1104, 32, 8 },    { 0, -1056, -768, 0 },      { -192, -1056, -768, 129 }, { -32, -1120, -768, 134 },
    { -96, -1024, -768, 131 }, { -256, -1048, -768, 132 }, { -32, -1096, -768, 130 },  { -80, -1152, -768, 137 },
};

/* 0x800F6858 */
PositionSpot g_stage3ACue7SulphurBottomCannonShellSpots[12] = {
    { -64, -1088, -32, 0 },   { 16, -1072, -384, 0 },  { -32, -1120, -384, 0 }, { -128, -1128, -384, 0 },
    { -128, -1152, -384, 0 }, { -80, -1152, -384, 0 }, { -32, -1168, -384, 0 }, { 0, -1088, -384, 0 },
    { -40, -1072, -384, 0 },  { -80, -1072, -384, 0 }, { 4, -1096, -384, 0 },   { -128, -1056, -384, 0 },
};

/* 0x800F68B8 */
ModelSpot g_stage3AExplosionSpots[3] = {
    { 320, 0, -3072, 576 },
    { 400, 0, -3080, 512 },
    { 384, 0, -3048, -32000 },
};

/* 0x800F6798 */
PositionSpot g_stage3ACutsceneBattleEffectSpots[8] = {
    { -384, -2304, -192, 64 },   { 256, -1856, 64, 67 },   { -512, -896, -1152, 193 }, { 256, -800, -928, 201 },
    { -256, -1152, -1088, 202 }, { 128, -928, -768, 202 }, { 160, -844, -832, 206 },   { 256, -896, -1088, 203 },
};

/* 0x800F5BDC */
EntitySpawn g_stage3AEventGeetz[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x00, 0x3F, 0, 3, 0, { 0, 0, 0, 0 }, 0, -1024, 0, 0 },
};

void Stage3AEvent_FixRandomSeedAndStart(EventScene *scene);
void Stage3AEvent_RunSkippableTimeline(EventScene *scene);
void Stage3AEvent_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800F678C */
EventSceneStepFunc g_stage3AEventSteps[] = {
    Stage3AEvent_FixRandomSeedAndStart,
    Stage3AEvent_RunSkippableTimeline,
    Stage3AEvent_RestoreRandomSeedAndFinish,
};

/* clang-format off */
/* 0x800F5B3C */
EntitySpawn g_stage3AEventPart1SulphurBottomShip[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 4, SPAWN_ACTOR, 0x00, 0x27, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};
/* clang-format on */

/* 0x800F5B50 */
EntitySpawn g_stage3AEventPart1ForbiddenIslandStorm[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, 0x0C, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 512, 2688, 0 },
};

/* 0x800F5B64 */
EntitySpawn g_stage3AEventPart1Bluecher[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 2048 },
};
