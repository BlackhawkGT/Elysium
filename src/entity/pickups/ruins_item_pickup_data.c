#include "collision_shape.h"
#include "effect_functions.h"
#include "entity_callback_tables.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void SaulKadaRuinsKey_Remove2(struct Model *self);
void SaulKadaRuinsKey_Variant3_StayUp(Model *self);
void SaulKadaRuinsKey_Variant3_Sink(Model *self);
void SaulKadaRuinsKey_Variant3_Resurface(Model *self);
void SaulKadaRuinsKey_Variant3_WaitAfterSinking(Model *self);
void SaulKadaRuinsKey_Variant3_WaitToBeMoved(Model *self);
void SaulKadaRuinsKey_Variant2_AttachToParentPart(Model *self);
void SaulKadaRuinsKey_Variant2_FallAndBounce(Model *self);

/* 0x80106E58 */
ModelFunc g_saulKadaRuinsKeyVariant3Steps[] = {
    SaulKadaRuinsKey_Variant3_StayUp,        SaulKadaRuinsKey_Variant3_Sink,
    SaulKadaRuinsKey_Variant3_Resurface,     SaulKadaRuinsKey_Variant3_WaitAfterSinking,
    SaulKadaRuinsKey_Variant3_WaitToBeMoved,
};

/* 0x80106E84 */
ModelFunc g_saulKadaRuinsKeyVariant2Steps[] = {
    SaulKadaRuinsKey_Variant2_AttachToParentPart,
    SaulKadaRuinsKey_Variant2_FallAndBounce,
};

void NinoRuinsDoorKey_Init(Model *self);
void RuinsItemPickup_State0(Model *self);
void NinoRuinsDoorKey_WaitForPickup(Model *self);
void NinoRuinsDoorKey_DrainRuins(Model *self);
void FlyingRuinsItem_Init(Model *self);
void FlyingRuinsItem_FlyOff(Model *self);
void SaulKadaRuinsKey_Variant3_Init(Model *self);
void SaulKadaRuinsKey_Variant3_RunStep(Model *self);

/* 0x800FA2A0 in DAT/ST3501T.BIN */
ModelFunc g_ninoRuinsDoorKeyStates[] = {
    NinoRuinsDoorKey_Init,
    NinoRuinsDoorKey_WaitForPickup,
    NinoRuinsDoorKey_DrainRuins,
};

/* 0x80106C58 */
ModelFunc g_flyingRuinsItemStates[] = {
    FlyingRuinsItem_Init,
    FlyingRuinsItem_FlyOff,
    RemoveModelState,
};

/* 0x80106E4C */
ModelFunc g_saulKadaRuinsKeyVariant3States[] = {
    SaulKadaRuinsKey_Variant3_Init,
    SaulKadaRuinsKey_Variant3_RunStep,
    RemoveModelState,
};

void SaulKadaRuinsKey_Variant1_Init(Model *self);
void SaulKadaRuinsKey_Variant1_DropAndSink(Model *self);
void SaulKadaRuinsKey_Remove();

/* 0x80106E8C */
ModelFunc g_saulKadaRuinsKeyVariant1States[] = {
    SaulKadaRuinsKey_Variant1_Init,
    SaulKadaRuinsKey_Variant1_DropAndSink,
    SaulKadaRuinsKey_Remove,
};

void SaulKadaRuinsKey_Variant2_Init(Model *self);
void SaulKadaRuinsKey_Variant2_RunStep(Model *self);

/* 0x80106E78 */
ModelFunc g_saulKadaRuinsKeyVariant2States[] = {
    SaulKadaRuinsKey_Variant2_Init,
    SaulKadaRuinsKey_Variant2_RunStep,
    SaulKadaRuinsKey_Remove2,
};

/* 0x800ED970 */
CollisionShape g_bobbingRuinsItemCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x800FB400 */
CollisionShape g_motherZoneKeyCollisionShape = { -40, 40, -128, 128, -40, 40 };

/* 0x80106E40 */
CollisionShape g_saulKadaRuinsKeyVariant3CollisionShape = { -32, 32, -96, 96, -32, 32 };

/* 0x80106E6C */
CollisionShape g_saulKadaRuinsKeyCollisionShape = { -32, 32, -96, 96, -32, 32 };

void RuinsItemInHand_Init(Model *self);
void RuinsItemInHand_FollowHand(Model *self);

/* 0x800F988C */
ModelFunc g_ruinsItemInHandStates[] = {
    RuinsItemInHand_Init,
    RuinsItemInHand_FollowHand,
    RemoveModelState,
};

void NinoRuinsCKeyPickup_InitCollectible(Model *self);
void NinoRuinsCKeyPickup_CollectOnTouch(Model *self);

/* 0x800FC660 in DAT/ST37T.BIN */
ModelFunc g_ninoRuinsCKeyPickupStates[] = {
    NinoRuinsCKeyPickup_InitCollectible,
    NinoRuinsCKeyPickup_CollectOnTouch,
    RemoveModelState,
};

void RuinsItemPickup_WaitToBeTaken(Model *self);

/* 0x80106C4C in DAT/ST14T.BIN */
ModelFunc g_ruinsItemPickupStates[] = {
    RuinsItemPickup_State0,
    RuinsItemPickup_WaitToBeTaken,
    RemoveModelState,
};
