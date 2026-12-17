#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "small_actors.h"
#include "state_tables.h"
#include "shu_callbacks.h"
#include "sound_names.h"

/* 0x800F6DB4 */
void Shu_RunVariantBehavior(Actor *self)
{
    int variant;
    ShuData *data = SHU_DATA(self);
    variant = self->variant;
    if (variant & 0x80) {
        if (60 <= data->damageTaken)
            self->tint = ENTITY_TINT_HALF;
        else
            self->tint = ENTITY_TINT_NORMAL;
        g_shuModes[variant & 0x7f](self);
    } else {
        g_shuScriptedSteps[variant](self);
    }
}

/* 0x800F7FDC */
void Shu_FallAfterHit(Actor *self)
{
    int landed;
    ShuData *data = SHU_DATA(self);
    if ((data->faceData.collision.hit.flags & HIT_BODY) != 0) {
        data->status |= SHU_NO_HIT_SPHERE;
        AdjustReputation((uint32_t)(-g_entityStats[self->type]->reputationCost) << 2);
    }
    landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        ENTITY_RESET_PHASE(self);
        self->step++;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->airborne = 0;
        data->status &= ~SHU_THROWN;
        PlaySoundAt(SOUND_SHU_LAND, &self->position.coordinates);
    }
    Shu_MoveWithCollision(self);
}

/* 0x8010381C */
ActorFunc g_shuModes[2] = {
    Shu_RunStayingSteps,
    Shu_RunWanderingSteps,
};
