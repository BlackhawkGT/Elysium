#include "townsperson.h"
#include "townsperson_callbacks.h"
#include "callback_adapters.h"
#include "character_functions.h"
#include "joe_steps.h"
#include "state_tables.h"
#include "townsperson_city_scene.h"
#include "townsperson_collision.h"
#include "townsperson_elysium.h"
#include "townsperson_functions.h"
#include "townsperson_pokte_route_calls.h"
#include "townsperson_talker_states.h"
#include "townsperson_yosyonke_walk.h"
#include "townsperson_kimotoma_states.h"
#include "menus.h"
#include "main_memory_card.h"
#include "save_game_menu_status.h"
#include "entity_helpers.h"
#include "collision_shape.h"
#include "model_variant_data.h"
#include "scalar_types.h"
#include "sound_names.h"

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
void Townsperson_PlayTalkAnimationUntilFlag(Actor *self);
void Townsperson_YosyonkeAVariant2_FallToFloor(Actor *self);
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

/* 0x800F49CC in DAT/ST08T.BIN */
ActorFunc g_townspersonYosyonkeAVariant2Steps[] = {
    Townsperson_StandIdleOnce,
    Townsperson_PlayTalkAnimationUntilFlag,
    Townsperson_YosyonkeAVariant2_FallToFloor,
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
ActorFunc g_townspersonYosyonkeCondominiumScripts[] = {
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

void LoadGameMenu_Close(LoadGameMenu *menu);
void RunSaveGameCardPrompt2(LoadGameMenu *menu, MainMemoryCardState *card);
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card);
void ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card);
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card);
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card);

/* 0x800F1488 in DAT/ST0BT.BIN; 30 stage files have a copy. */
LoadGameMenuStep g_saveGameMenuSteps[] = {
    { .menu = LoadGameMenu_Close },        { .menu = LoadGameMenu_Close },   { .withCard = RunSaveGameCardPrompt2 },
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_townsperson_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST04T.BIN", (void *)&g_flutterATalkingNpcStates, sizeof(g_flutterATalkingNpcStates)},
    {"DAT/ST04T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST04T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST08T.BIN", (void *)&g_flutterATalkingNpcStates, sizeof(g_flutterATalkingNpcStates)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeAScripts, sizeof(g_townspersonYosyonkeAScripts)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeAVariant2Steps, sizeof(g_townspersonYosyonkeAVariant2Steps)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeExtraCollisionShapes, sizeof(g_townspersonYosyonkeExtraCollisionShapes)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonYosyonkeVariant1Steps, sizeof(g_townspersonYosyonkeVariant1Steps)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeCityCollisionShape, sizeof(g_townspersonYosyonkeCityCollisionShape)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeCityScripts, sizeof(g_townspersonYosyonkeCityScripts)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeCityVariant3Scripts, sizeof(g_townspersonYosyonkeCityVariant3Scripts)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeExtraCollisionShapes, sizeof(g_townspersonYosyonkeExtraCollisionShapes)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonYosyonkeVariant1Steps, sizeof(g_townspersonYosyonkeVariant1Steps)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonYosyonkeBScripts, sizeof(g_townspersonYosyonkeBScripts)},
    {"DAT/ST0BT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST0BT.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1001T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST1001T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1001T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST10T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST10T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST10T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST14T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST14T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1703T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST1703T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1704T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST1704T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1706T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST1706T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST17T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST17T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1802T.BIN", (void *)&g_townspersonNinoHangarCollisionShape, sizeof(g_townspersonNinoHangarCollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_townspersonNinoHangarExtraCollisionShapes, sizeof(g_townspersonNinoHangarExtraCollisionShapes)},
    {"DAT/ST1802T.BIN", (void *)&g_townspersonNinoHangarStates, sizeof(g_townspersonNinoHangarStates)},
    {"DAT/ST1804T.BIN", (void *)&g_townspersonNinoHangarCollisionShape, sizeof(g_townspersonNinoHangarCollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_townspersonNinoHangarExtraCollisionShapes, sizeof(g_townspersonNinoHangarExtraCollisionShapes)},
    {"DAT/ST1804T.BIN", (void *)&g_townspersonNinoHangarStates, sizeof(g_townspersonNinoHangarStates)},
    {"DAT/ST18T.BIN", (void *)&g_townspersonNinoHangarCollisionShape, sizeof(g_townspersonNinoHangarCollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_townspersonNinoHangarExtraCollisionShapes, sizeof(g_townspersonNinoHangarExtraCollisionShapes)},
    {"DAT/ST18T.BIN", (void *)&g_townspersonNinoHangarStates, sizeof(g_townspersonNinoHangarStates)},
    {"DAT/ST1902T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1902T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST19T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST19T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1D01T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1DT.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST1DT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1DT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1F01T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1F02T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST1FT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST20T.BIN", (void *)&g_kitoCutsceneVariant11Script, sizeof(g_kitoCutsceneVariant11Script)},
    {"DAT/ST20T.BIN", (void *)&g_kitoCutsceneVariant12Script, sizeof(g_kitoCutsceneVariant12Script)},
    {"DAT/ST20T.BIN", (void *)&g_kitoVillageVariant2Script, sizeof(g_kitoVillageVariant2Script)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonKitoCollisionShape, sizeof(g_townspersonKitoCollisionShape)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST23T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST23T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST23T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST23T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST24T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST24T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonPokteStates, sizeof(g_townspersonPokteStates)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonPokteSteps, sizeof(g_townspersonPokteSteps)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST26T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST26T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST26T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST26T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST2901T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST2901T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST29T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST29T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageCollisionShape, sizeof(g_kimotomaHostageCollisionShape)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageCryIntervals, sizeof(g_kimotomaHostageCryIntervals)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageHelpCries, sizeof(g_kimotomaHostageHelpCries)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageIdleTimes, sizeof(g_kimotomaHostageIdleTimes)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageLateHelpCries, sizeof(g_kimotomaHostageLateHelpCries)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaHostageStates, sizeof(g_kimotomaHostageStates)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST2FT.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST2FT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST3501T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST3501T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST3501T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST35T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST35T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST35T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST35T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonKimotomaECollisionShape, sizeof(g_townspersonKimotomaECollisionShape)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonKimotomaEStates, sizeof(g_townspersonKimotomaEStates)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST3CT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3FT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST3FT.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST40T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST40T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonElysiumCollisionShapes, sizeof(g_townspersonElysiumCollisionShapes)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonElysiumModels, sizeof(g_townspersonElysiumModels)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonElysiumVariant1Kinds, sizeof(g_townspersonElysiumVariant1Kinds)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonYosyonkeCondominiumCollisionShape, sizeof(g_townspersonYosyonkeCondominiumCollisionShape)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonYosyonkeCondominiumExtraCollisionShapes, sizeof(g_townspersonYosyonkeCondominiumExtraCollisionShapes)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonYosyonkeCondominiumScripts, sizeof(g_townspersonYosyonkeCondominiumScripts)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonYosyonkeDCollisionShape, sizeof(g_townspersonYosyonkeDCollisionShape)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonYosyonkeDScripts, sizeof(g_townspersonYosyonkeDScripts)},
    {"DAT/ST48T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST48T.BIN", (void *)&g_talkingNpcStates, sizeof(g_talkingNpcStates)},
    {"DAT/ST48T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST48T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonCollisionShape, sizeof(g_townspersonCollisionShape)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonIdleTimes, sizeof(g_townspersonIdleTimes)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonIdleTurns, sizeof(g_townspersonIdleTurns)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonLargeExtraShape, sizeof(g_townspersonLargeExtraShape)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonLookModes, sizeof(g_townspersonLookModes)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonSmallExtraShape, sizeof(g_townspersonSmallExtraShape)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonStates, sizeof(g_townspersonStates)},
    {"DAT/ST4CT.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST4CT.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST4CT.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST4CT.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {"DAT/ST56T.BIN", (void *)&g_fixedMessageNpcStates, sizeof(g_fixedMessageNpcStates)},
    {"DAT/ST56T.BIN", (void *)&g_saveGameMenuSteps, sizeof(g_saveGameMenuSteps)},
    {"DAT/ST56T.BIN", (void *)&g_townspersonTalkingCollisionShape, sizeof(g_townspersonTalkingCollisionShape)},
    {"DAT/ST56T.BIN", (void *)&g_townspersonTalkingExtraCollisionShapes, sizeof(g_townspersonTalkingExtraCollisionShapes)},
    {0},
};
