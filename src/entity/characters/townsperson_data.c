#include "callback_adapters.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "entity_helpers.h"
#include "game_globals.h"
#include "joe_steps.h"
#include "main_memory_card.h"
#include "menus.h"
#include "model_variant_data.h"
#include "save_game_menu_status.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_callbacks.h"
#include "townsperson_city_scene.h"
#include "townsperson_collision.h"
#include "townsperson_data.h"
#include "townsperson_elysium.h"
#include "townsperson_functions.h"
#include "townsperson_kimotoma_states.h"
#include "townsperson_pokte_route_calls.h"
#include "townsperson_talker_states.h"
#include "townsperson_yosyonke_a_update.h"
#include "townsperson_yosyonke_walk.h"

void Townsperson_NinoHangar_RunStep(Actor *self);
void Townsperson_Init(Actor *self);
void Townsperson_RunBehaviorSteps(Actor *self);
void Townsperson_DoNothing(Actor *self);
void Townsperson_DoNothing2(Actor *self);
void Townsperson_TalkWhenExamined(Actor *self, TownspersonTalkerData *data);
void Townsperson_FixedMessageNpc_HoldConversation(Actor *self, TownspersonTalkerData *data);
void Townsperson_TalkingNpc_RunStep(Actor *self, void *track);
void Townsperson_FlutterA_TalkingNpc_RunStep(Actor *self, void *track);

/* 0x800EE218 in DAT/ST1AT.BIN */
ActorFunc g_townspersonStates[4] = {
    Townsperson_Init,
    Townsperson_RunBehaviorSteps,
    Townsperson_DoNothing,
    Townsperson_DoNothing2,
};

/* 0x800EB778 in DAT/ST56T.BIN */
void (*g_fixedMessageNpcSteps[2])(Actor *self, TownspersonTalkerData *data) = {
    Townsperson_TalkWhenExamined,
    Townsperson_FixedMessageNpc_HoldConversation,
};

void Townsperson_JunkShopScene_Roll(Actor *self, EventScene *scene);
void Townsperson_JunkShopScene_Joe(Actor *self, EventScene *scene);
void Townsperson_JunkShopScene_Shopkeeper(Actor *self, EventScene *scene);
void Townsperson_TalkingNpc_Init(Actor *self, void *context);
void Townsperson_ShuComesHome(Actor *self, EventScene *scene);
void Townsperson_KitoCutsceneVariant11(Actor *self, EventScene *scene);
void Townsperson_KitoCutsceneVariant12(Actor *self, EventScene *scene);
void Townsperson_Pokte_Init(Actor *self);
void Townsperson_Pokte_RunBehaviorSteps(Actor *self);
void Townsperson_WalkAndLookAround(Actor *self);
void Townsperson_RunIdleKind(Actor *self);
void Townsperson_TalkToPlayer(Actor *self);
void Townsperson_WatchPlayerWhileNear(Actor *self);
void Townsperson_YosyonkeCity_RollRunsAhead(Actor *self, EventScene *scene);
void IdleUntilPlayerMovesAway(Actor *self);
void Townsperson_WalkToTargetPoint(Actor *self);
void Townsperson_RunToTargetPoint(Actor *self);
void Townsperson_WanderTowardPlayer(Actor *self);
void Townsperson_PlayTalkAnimation(Actor *self);
void Townsperson_YosyonkeVariant1_FallToFloor(Actor *self);
void Townsperson_WalkToPlayerPosition(Actor *self);
void KimotomaHostage_Init(Actor *self);
void KimotomaHostage_FacePlayerAndCallForHelp(Actor *self);
void Townsperson_ElysiumVariant1_TurnHeadAndAnimate(Actor *self);
void Townsperson_NinoHangar_Init(Actor *self);

void Townsperson_YosyonkeCityVariant3_Script0(Actor *self, EventScene *scene);

/* 0x800F2AA0 in DAT/ST09T.BIN */
ActorSceneFunc g_townspersonYosyonkeCityVariant3Scripts[] = {
    Townsperson_YosyonkeCityVariant3_Script0,
};

/* 0x800F1FAC in DAT/ST04T.BIN */
ActorDataFunc g_talkingNpcStates[] = {
    Townsperson_TalkingNpc_Init,
    Townsperson_TalkingNpc_RunStep,
    RemoveActorFromDataState,
};

ActorDataFunc g_flutterATalkingNpcStates[] = {
    Townsperson_TalkingNpc_Init,
    Townsperson_FlutterA_TalkingNpc_RunStep,
    RemoveActorFromDataState,
};

/* 0x800F23B8 in DAT/ST20T.BIN */
ActorSceneFunc g_kitoVillageVariant2Script[] = {
    Townsperson_ShuComesHome,
};

/* 0x800F23BC in DAT/ST20T.BIN */
ActorSceneFunc g_kitoCutsceneVariant11Script[] = {
    Townsperson_KitoCutsceneVariant11,
};

/* 0x800F23C0 in DAT/ST20T.BIN */
ActorSceneFunc g_kitoCutsceneVariant12Script[] = {
    Townsperson_KitoCutsceneVariant12,
};

/* 0x800F253C in DAT/ST24T.BIN */
ActorFunc g_townspersonPokteStates[] = {
    Townsperson_Pokte_Init,
    Townsperson_Pokte_RunBehaviorSteps,
    Townsperson_DoNothing,
    Townsperson_DoNothing2,
};

/* 0x800F254C in DAT/ST24T.BIN */
ActorFunc g_townspersonPokteSteps[] = {
    Townsperson_WalkAndLookAround,    Townsperson_RunIdleKind,         Townsperson_TalkToPlayer,
    Townsperson_WatchPlayerWhileNear, Townsperson_Pokte_WaitAfterBump,
};

/* 0x800F2A90 in DAT/ST09T.BIN */
ActorSceneFunc g_townspersonYosyonkeCityScripts[] = {
    Townsperson_YosyonkeCity_RollRunsAhead,
};

/* 0x800F2AE4 in DAT/ST08T.BIN */
ActorFunc g_townspersonYosyonkeVariant1Steps[] = {
    IdleUntilPlayerMovesAway,         Townsperson_WalkToTargetPoint, Townsperson_RunToTargetPoint,
    Townsperson_WanderTowardPlayer,   Townsperson_PlayTalkAnimation, Townsperson_YosyonkeVariant1_FallToFloor,
    Townsperson_WalkToPlayerPosition,
};

/* 0x800F3D0C in DAT/ST2BT.BIN */
ActorFunc g_kimotomaHostageStates[] = {
    KimotomaHostage_Init,
    KimotomaHostage_FacePlayerAndCallForHelp,
};

/* 0x800FE380 in DAT/ST40T.BIN */
ActorFunc g_townspersonElysiumVariant1Kinds[] = {
    Townsperson_ElysiumVariant1_TurnHeadAndAnimate,
};

/* 0x80107338 in DAT/ST1802T.BIN */
ActorFunc g_townspersonNinoHangarStates[] = {
    Townsperson_NinoHangar_Init,
    Townsperson_NinoHangar_RunStep,
};

void Townsperson_HospitalScene_Roll(Actor *self, EventScene *scene);
void Townsperson_YosyonkeCondominium_Script0(Actor *self);
void Townsperson_YosyonkeCondominium_Script1(Actor *self);
void Townsperson_JoesLabScene_Roll(Actor *self, EventScene *scene);
void Townsperson_JoesLabScene_MariasDaughter(Actor *self, EventScene *scene);
void Townsperson_KimotomaEVariant1_Init(Actor *self);

/* 0x800ED390 in DAT/ST47T.BIN */
ActorSceneFunc g_townspersonYosyonkeDScripts[] = {
    Townsperson_HospitalScene_Roll,
};

/* 0x800ED3A0 in DAT/ST47T.BIN */
Handler g_townspersonYosyonkeCondominiumScripts[] = {
    Townsperson_YosyonkeCondominium_Script0,
    Townsperson_YosyonkeCondominium_Script1,
};

/* 0x800EFDA8 in DAT/ST0AT.BIN */
ActorSceneFunc g_townspersonYosyonkeBScripts[] = {
    Townsperson_JunkShopScene_Roll,
    Townsperson_JunkShopScene_Joe,
    Townsperson_JunkShopScene_Shopkeeper,
};

/* 0x800F49D8 in DAT/ST08T.BIN */
ActorSceneFunc g_townspersonYosyonkeAScripts[] = {
    Townsperson_JoesLabScene_Roll,
    Townsperson_JoesLabScene_MariasDaughter,
};

/* 0x800FE284 in DAT/ST3BT.BIN */
ActorFunc g_townspersonKimotomaEStates[] = {
    Townsperson_KimotomaEVariant1_Init,
    Townsperson_KimotomaEVariant1_RunVariant,
};

void Townsperson_FixedMessageNpc_RunStep(Actor *self, void *data);

/* 0x80106400 in DAT/ST14T.BIN */
ActorDataFunc g_fixedMessageNpcStates[] = {
    Townsperson_TalkingNpc_Init,
    Townsperson_FixedMessageNpc_RunStep,
    RemoveActorFromDataState,
};

void SaveGameMenu_Close(LoadGameMenu *menu);
void RunSaveGameCardPrompt2(LoadGameMenu *menu, MainMemoryCardState *card);
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card);
void ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card);
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card);
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card);

/* 0x800F1488 in DAT/ST0BT.BIN; 30 stage files have a copy. */
LoadGameMenuStep g_saveGameMenuSteps[] = {
    { .menu = SaveGameMenu_Close },        { .menu = SaveGameMenu_Close },   { .withCard = RunSaveGameCardPrompt2 },
    { .withCard = RunSaveGameCardFormat }, { .withCard = ScanSaveGameCard }, { .withCard = ChooseSaveGameSlot },
    { .withCard = WriteSaveGame },
};

void Townsperson_TalkingNpc_HoldConversation(Actor *self, TownspersonTalkerData *data);
void Townsperson_FlutterA_TalkingNpc_HoldConversation(Actor *self, TownspersonTalkerData *data);

/* 0x800F1FB8 */
void (*g_talkingNpcSteps[])(Actor *self, TownspersonTalkerData *data) = {
    Townsperson_TalkWhenExamined,
    Townsperson_TalkingNpc_HoldConversation,
};

/* 0x800ED394 */
CollisionShape g_townspersonYosyonkeDCollisionShape = {
    -32, 32, -192, 0, -32, 32,
};

/* 0x800ED3A8 */
/* Nothing reads the second box. */
CollisionShape g_townspersonYosyonkeCondominiumCollisionShape[2] = {
    { -32, 32, -192, 0, -32, 32 },
    { -16, 16, -16, 0, -16, 16 },
};

/* 0x800ED3C0 */
CollisionCylinder g_townspersonYosyonkeCondominiumExtraCollisionShapes[1] = {
    { 0, 0, 0, 16, -64, 64 },
};

/* 0x800EF3B8 in DAT/ST00T.BIN */
CollisionShape g_townspersonCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800EF3C4 in DAT/ST00T.BIN */
CollisionCylinder g_townspersonSmallExtraShape = {
    0, 0, 0, 64, -64, 64,
};

/* 0x800EF3D0 in DAT/ST00T.BIN */
CollisionCylinder g_townspersonLargeExtraShape = {
    0, 0, 0, 128, -128, 128,
};

/* 0x800EF690 in DAT/ST00T.BIN */
uint8_t g_townspersonLookModes[8] = {
    5, 8, 5, 7, 5, 7, 6, 8,
};

/* 0x800EF698 in DAT/ST00T.BIN */
uint16_t g_townspersonIdleTimes[8] = {
    90, 120, 150, 120, 150, 120, 90, 120,
};

/* 0x800EF6A8 in DAT/ST00T.BIN */
/* Each bit, from the top, says whether to turn on that step. */
uint16_t g_townspersonIdleTurns[4] = {
    0x2808,
    0xc98a,
    0xb38c,
    0x0100,
};

/* 0x800F05FC in DAT/ST04T.BIN */
CollisionShape g_townspersonTalkingCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800F0608 in DAT/ST04T.BIN */
CollisionCylinder g_townspersonTalkingExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F23C4 */
CollisionShape g_townspersonKitoCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800F2A94 */
CollisionShape g_townspersonYosyonkeCityCollisionShape = {
    -32, 32, -192, 0, -32, 32,
};

/* 0x800F2AD0 in DAT/ST08T.BIN */
CollisionCylinder g_townspersonYosyonkeExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F3D00 */
CollisionShape g_kimotomaHostageCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F3D14 */
int16_t g_kimotomaHostageIdleTimes[16] = {
    0, 15, 30, 15, 0, 15, 30, 15, 0, 15, 30, 15, 0, 15, 30, 15,
};

/* 0x800F3D34 */
uint16_t g_kimotomaHostageHelpCries[4] = {
    0x23a,
    0x23b,
    0x23a,
    0x23c,
};

/* 0x800F3D3C */
uint16_t g_kimotomaHostageLateHelpCries[4] = {
    0x23d,
    SOUND_KIMOTOMA_HOSTAGE_CALL,
    0x23d,
    0x23b,
};

/* 0x800F3D44 */
uint16_t g_kimotomaHostageCryIntervals[16] = {
    120, 90, 60, 150, 120, 90, 120, 150, 120, 90, 60, 150, 120, 90, 120, 150,
};

/* 0x800FE278 */
CollisionShape g_townspersonKimotomaECollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800FE384 */
CollisionShape g_townspersonElysiumCollisionShapes[1] = {
    { -32, 32, -160, 0, -32, 32 },
};

/* 0x800FE390 */
ModelShadow g_townspersonElysiumModels[1] = {
    { 53, 48, 352 },
};

/* 0x80107320 */
CollisionShape g_townspersonNinoHangarCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x8010732C */
CollisionCylinder g_townspersonNinoHangarExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F23AC */
struct CollisionShape g_townspersonKitoWalkCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EE29C in DAT/ST1AT.BIN */
uint8_t g_routeTwoWayTurnChoices[8] = {
    4, 1, 4, 1, 4, 4, 4, 1,
};

/* 0x800EE2A4 in DAT/ST1AT.BIN */
uint8_t g_routeThreeWayTurnChoices[8] = {
    1, 2, 3, 2, 1, 2, 3, 2,
};

/* 0x800EE2AC in DAT/ST1AT.BIN */
uint8_t *g_routeTurnChoices[8] = {
    0, g_routeTwoWayTurnChoices, g_routeThreeWayTurnChoices, 0,
    0, g_routeTwoWayTurnChoices, g_routeThreeWayTurnChoices, 0,
};

void Townsperson_YosyonkeVariant1_Init(Actor *self);
void Townsperson_YosyonkeVariant1_RunFollowerSteps(Actor *self);
void Townsperson_YosyonkeAVariant2_RunStepsAndTalk(Actor *self);

/* 0x800F2ADC in DAT/ST08T.BIN; DAT/ST09T.BIN has a copy. */
ActorFunc g_townspersonYosyonkeVariant1States[] = {
    Townsperson_YosyonkeVariant1_Init,
    Townsperson_YosyonkeVariant1_RunFollowerSteps,
};

/* 0x800F49C4 in DAT/ST08T.BIN */
ActorFunc g_townspersonYosyonkeAVariant2States[] = {
    Townsperson_YosyonkeAVariant2_Init,
    Townsperson_YosyonkeAVariant2_RunStepsAndTalk,
};

/* 0x800F49E0 */
CollisionShape g_townspersonYosyonkeACollisionShape = {
    -32, 32, -192, 0, -32, 32,
};

void Townsperson_WaitAfterBump(Actor *self);

/* 0x800EE228 in DAT/ST1AT.BIN */
ActorFunc g_townspersonBehaviorSteps[5] = {
    Townsperson_WalkAndLookAround,    Townsperson_RunIdleKind,   Townsperson_TalkToPlayer,
    Townsperson_WatchPlayerWhileNear, Townsperson_WaitAfterBump,
};

void SetRouteTarget(Actor *self);
void WalkToRouteTarget(Actor *self);
void Townsperson_TakeRandomRouteBranch(Actor *self);
void Townsperson_SteerAwayFromWalls(Actor *self);
void Townsperson_WaitAndWatchPlayer(Actor *self);

/* 0x800EE23C in DAT/ST1AT.BIN */
ActorFunc g_townspersonWalkPhases[5] = {
    SetRouteTarget,
    WalkToRouteTarget,
    Townsperson_TakeRandomRouteBranch,
    Townsperson_SteerAwayFromWalls,
    Townsperson_WaitAndWatchPlayer,
};

void Townsperson_KimotomaE_AnimateByCueTime(Actor *self, EventScene *scene);
void Townsperson_KimotomaE_HideAndWaitForCue(Actor *self, EventScene *scene);
void Townsperson_LeapWithPartner(Actor *self, EventScene *scene);

/* 0x800FE28C */
ActorSceneFunc g_townspersonKimotomaESteps[] = {
    Townsperson_KimotomaE_AnimateByCueTime,
    Townsperson_KimotomaE_HideAndWaitForCue,
    Townsperson_LeapWithPartner,
};
