#include "scene_actors.h"
#include "actor_cue_waits.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "yuna_body_mother_zone.h"
#include "yuna_stage1c_scene.h"
#include "collision_shape.h"
#include "scalar_types.h"

void YunaBody_Stage1C_Variant0_TalkOnCue0(Actor *self);
void YunaBody_Stage1C_Variant0_TalkOnCue1(Actor *self);
void YunaBody_Stage1C_Variant0_HopForwardOnCue2(Actor *self);
void YunaBody_MotherZoneF_InitAndWalkOnCue2(Actor *self, EventScene *scene);
void YunaBody_MotherZoneF_TalkOnCue4(Actor *self, EventScene *scene);
void YunaBody_MotherZoneF_PoseOnCue5(Actor *self, EventScene *scene);
void YunaBody_MotherZoneF_TalkOnCue6(Actor *self, EventScene *scene);
void YunaBody_MotherZoneF_TalkOnCue7(Actor *self, EventScene *scene);

/* 0x800F47B8 */
ActorFunc g_yunaBodyStage1CVariant0SceneSteps[] = {
    YunaBody_Stage1C_Variant0_TalkOnCue0,
    YunaBody_Stage1C_Variant0_TalkOnCue1,
    YunaBody_Stage1C_Variant0_HopForwardOnCue2,
};

/* 0x80101004 */
ActorSceneFunc g_yunaBodyMotherZoneFStates[] = {
    YunaBody_MotherZoneF_InitAndWalkOnCue2, YunaBody_MotherZoneF_WaitForCue3ToEnd, YunaBody_MotherZoneF_TalkOnCue4,
    YunaBody_MotherZoneF_PoseOnCue5,        YunaBody_MotherZoneF_TalkOnCue6,       YunaBody_MotherZoneF_TalkOnCue7,
};

void YunaBody_Stage52_Variant0_Talk(Actor *self, EventScene *scene);
void YunaBody_Stage52_Variant1_Talk(Actor *self, EventScene *scene);
void YunaBody_Stage1C_Init(Actor *self);

/* 0x800F203C */
ActorSceneFunc g_yunaBodyStage52Variants[] = {
    YunaBody_Stage52_Variant0_Talk,
    YunaBody_Stage52_Variant1_Talk,
};

/* 0x800F47AC */
ActorFunc g_yunaBodyStage1CStates[] = {
    YunaBody_Stage1C_Init,
    YunaBody_Stage1C_RunSceneStepAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_yunaBodyStage1CVariant0SceneSteps[];

/* 0x800F47C4 */
ActorFunc *g_yunaBodyStage1CSceneSteps[] = {
    g_yunaBodyStage1CVariant0SceneSteps,
};

/* 0x800F2044 */
CollisionShape g_yunaBodyCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62D0 */
SceneActorData *g_yunaBodyMotionTrack = 0;

/* 0x8010101C */
CollisionShape g_yunaBodyMotherZoneFCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_yuna_body_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyMotionTrack, sizeof(g_yunaBodyMotionTrack)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyStage1CSceneSteps, sizeof(g_yunaBodyStage1CSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyStage1CStates, sizeof(g_yunaBodyStage1CStates)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaBodyStage1CVariant0SceneSteps, sizeof(g_yunaBodyStage1CVariant0SceneSteps)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyCollisionShape, sizeof(g_yunaBodyCollisionShape)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52Variants, sizeof(g_yunaBodyStage52Variants)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFCollisionShape, sizeof(g_yunaBodyMotherZoneFCollisionShape)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFStates, sizeof(g_yunaBodyMotherZoneFStates)},
    {0},
};
