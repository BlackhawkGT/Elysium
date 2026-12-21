#include "effect_functions.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "scalar_types.h"

void RisingSmoke_Init(Model *self);
void RisingSmoke_AnimatePuffs(Model *self);

/* 0x800EF7F0 in DAT/ST00T.BIN; 50 other stage files have a copy. */
ModelFunc g_risingSmokeStates[] = {
    RisingSmoke_Init,
    RisingSmoke_AnimatePuffs,
};

void SwingingDoor_Init(Model *self);
void SwingingDoor_Swing(Model *self);
void SwingingDoor_Remove(Model *self);
void DoubleSwingingDoor_Init(Model *self);
void DoubleSwingingDoor_Swing(Model *self);
void DoubleSwingingDoor_Remove(Model *self);
void SlidingDoubleDoor_Init(Model *self);
void SlidingDoubleDoor_Slide(Model *self);
void SlidingDoubleDoor_Remove(Model *self);
void SlidingDoubleDoorFixedWidth_Init(Model *self);
void SlidingDoubleDoorFixedWidth_Slide(Model *self);
void SlidingDoubleDoorFixedWidth_Remove(Model *self);
void FlipUpDoor_Init(Model *self);
void FlipUpDoor_SwingUp(Model *self);
void FlipUpDoor_Remove(Model *self);

/* Each door's last state is its own copy of RemoveModelState. */
/* 0x800DCB7C in COMMON/GAME.BIN */
void (*g_swingingDoorStates[])(Model *) = {
    SwingingDoor_Init,
    SwingingDoor_Swing,
    SwingingDoor_Remove,
};

/* 0x800DCB90 in COMMON/GAME.BIN */
void (*g_doubleSwingingDoorStates[])(Model *) = {
    DoubleSwingingDoor_Init,
    DoubleSwingingDoor_Swing,
    DoubleSwingingDoor_Remove,
};

/* 0x800DCBAC in COMMON/GAME.BIN */
void (*g_slidingDoubleDoorStates[])(Model *) = {
    SlidingDoubleDoor_Init,
    SlidingDoubleDoor_Slide,
    SlidingDoubleDoor_Remove,
};

/* 0x800DCBC0 in COMMON/GAME.BIN */
void (*g_slidingDoubleDoorFixedWidthStates[])(Model *) = {
    SlidingDoubleDoorFixedWidth_Init,
    SlidingDoubleDoorFixedWidth_Slide,
    SlidingDoubleDoorFixedWidth_Remove,
};

/* 0x800DCD58 in COMMON/GAME.BIN */
void (*g_flipUpDoorStates[])(Model *) = {
    FlipUpDoor_Init,
    FlipUpDoor_SwingUp,
    FlipUpDoor_Remove,
};

void HomingTorpedoSmokeTrail_StartEmitting(Model *self);
void RisingSmoke_UpdateTrailPoints(Model *self);
void RisingSmoke_RemoveWhenDone(Model *self);

/* 0x800EF7F8 in DAT/ST00T.BIN */
ModelFunc g_risingSmokeSteps[] = {
    HomingTorpedoSmokeTrail_StartEmitting,
    RisingSmoke_UpdateTrailPoints,
    RisingSmoke_RemoveWhenDone,
};

void RuinsItemPickup_InitCollectible(Model *self);
void RuinsItemPickup_CollectOnTouch(Model *self);

/* 0x800FC660 in DAT/ST37T.BIN */
ModelFunc g_ninoRuinsCKeyPickupStates[] = {
    RuinsItemPickup_InitCollectible,
    RuinsItemPickup_CollectOnTouch,
    RemoveModelState,
};

/* 0x800EF804 in DAT/ST00T.BIN */
uint8_t g_risingSmokeFrames[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
