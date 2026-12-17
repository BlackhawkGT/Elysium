#include "bola_phase_tables.h"
#include "bola_pokte_steps.h"
#include "bola_kon.h"
#include "bola_calls.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F170C */
void Bola_MandaRuinsB_Variant2_RunSceneStep(Actor *self)
{
    g_bolaMandaRuinsBVariant2SceneSteps[self->step](self);
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F4AFC */
void Bola_MandaRuinsA_Variant1_RunVariant(Actor *self)
{
    g_bolaMandaRuinsAVariant1Variants[self->variant](self);
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F1FA0 */
void Bola_Variant0_RunVariant(Actor *self)
{
    g_bolaVariant0Variants[self->variant](self);
    if (BOLA_DATA(self)->hitCooldown != 0) {
        BOLA_DATA(self)->hitCooldown = BOLA_DATA(self)->hitCooldown - 1;
    }
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F08C4 */
void Bola_MandaRuinsB_Variant1_RunVariant(Actor *self)
{
    g_bolaMandaRuinsBVariant1Variants[self->variant](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F3DAC */
int TurnEntityTowardPoint(Actor *self, const EntityPosition *point, int turnSpeed)
{
    int turnLeft;
    uint32_t heading;
    heading = GetHeadingTo(point, &self->position.coordinates);
    turnLeft = TurnEntityToward((struct EntityBody *)self, heading, turnSpeed);
    return (turnLeft != 0) - 1;
}

/* 0x800F21EC */
void Bola_WaitForAreaSignal(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    if (self->phase == 0) {
        data->status = 0x4e;
        data->bobMode = 1;
        data->waitTimer = 600;
        self->animation = 4;
        RaiseAreaSignal((int)data->areaSignal, 0x20);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    data->waitTimer--;
    if (data->waitTimer != 0 && (ReadAreaSignal((int)data->areaSignal, 1) & 0x40) == 0) {
        return;
    }
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EDA18 */
void Bola_Pokte_RunSceneStep(Actor *self)
{
    g_bolaPokteSceneSteps[self->step](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x80107C90 */
ActorFunc g_bolaMandaRuinsAVariant1Variants[] = {
    Bola_MandaRuinsA_RunAppearSteps,
    Bola_MandaRuinsA_RunDefeatedSceneSteps,
};

/* 0x800F45D4 */
ActorFunc g_bolaPokteSceneSteps[] = {
    Bola_Pokte_AppearInDustRings,
    Bola_Pokte_PlayCue2Animations,
    Bola_Pokte_HideOnCue3,
    Bola_Pokte_ShowThenVanishOnCues,
};
