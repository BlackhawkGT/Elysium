#include "entity_helpers.h"
#include "game_functions.h"
#include "hover_gustaff.h"
#include "hover_gustaff_placement.h"
#include "hover_gustaff_steps.h"
#include "state_tables.h"
#include "world_units.h"

void HoverGustaff_RemoveActorState(struct Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_Init(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_RunStep(Actor *self);
void HoverGustaff_ChooseNextMove(Actor *self);
void HoverGustaff_AdvanceOnPlayer(Actor *self);
void HoverGustaff_ReturnHome(Actor *self);
void HoverGustaff_FireGuns(Actor *self);
void HoverGustaff_SprayFlames(Actor *self);
void HoverGustaff_AttackWithLockOn(Actor *self);
void HoverGustaff_FireMissiles(Actor *self);
void HoverGustaff_StartDefeat(Actor *self);

/* 0x80100934 */
ActorFunc g_hoverGustaffSaulKadaRuinsBVariant1States[] = {
    HoverGustaff_SaulKadaRuinsB_Variant1_Init,
    HoverGustaff_SaulKadaRuinsB_Variant1_RunStep,
    RemoveActorState,
};

/* 0x80106C18 */
ActorFunc g_hoverGustaffSteps[] = {
    HoverGustaff_ChooseNextMove, HoverGustaff_AdvanceOnPlayer,  HoverGustaff_ReturnHome,   HoverGustaff_FireGuns,
    HoverGustaff_SprayFlames,    HoverGustaff_AttackWithLockOn, HoverGustaff_FireMissiles, DoNothing,
    HoverGustaff_StartDefeat,
};

void HoverGustaff_SaulKadaRuinsB_Variant2_Init(Actor *self);

/* 0x80100950 */
Handler g_hoverGustaffSaulKadaRuinsBVariant2States[] = {
    HoverGustaff_SaulKadaRuinsB_Variant2_Init,
    HoverGustaff_SaulKadaRuinsB_Variant2_RunVariant,
    HoverGustaff_RemoveActorState,
};

/* 0x80106BF8 */
HoverGustaffPlacementData g_hoverGustaffPlacementData = {
    { { WORLD_UNITS(512) }, { WORLD_UNITS(-320) }, { WORLD_UNITS(512) } }, { { 256, -256 }, { 256, 256 } }
};

void HoverGustaff_SaulKadaRuinsB_Variant1_FlyIn(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_Flinch(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_CarryTargetAndDrop(Actor *self);

/* 0x80100940 */
ActorFunc g_hoverGustaffSaulKadaRuinsBVariant1Steps[] = {
    HoverGustaff_SaulKadaRuinsB_Variant1_FlyIn,
    HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget,
    HoverGustaff_SaulKadaRuinsB_Variant1_Flinch,
    HoverGustaff_SaulKadaRuinsB_Variant1_CarryTargetAndDrop,
};

void HoverGustaff_Variant1_MoveForwardOnCue(Actor *self, EventScene *scene);
void HoverGustaff_Variant1_FlashUntilCue(Actor *self, EventScene *scene);

/* 0x80106C48 */
ActorSceneFunc g_hoverGustaffVariant1SceneVariants[] = {
    HoverGustaff_Variant1_MoveForwardOnCue,
    HoverGustaff_Variant1_FlashUntilCue,
};

void HoverGustaff_Variant1_Init(Actor *self);
void HoverGustaff_Variant1_RunVariant(Actor *self, EventScene *scene);

/* 0x80106C3C */
Handler g_hoverGustaffVariant1States[] = {
    HoverGustaff_Variant1_Init,
    HoverGustaff_Variant1_RunVariant,
    RemoveActorState,
};

/* 0x8010095C */
ActorSceneFunc g_hoverGustaffSaulKadaRuinsBVariant2Variants[] = {
    HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMotion,
    HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMovement,
    DoNothing,
    HoverGustaff_SaulKadaRuinsB_Variant2_UpdateEntrance,
};
