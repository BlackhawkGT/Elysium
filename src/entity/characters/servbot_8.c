#include "angles.h"
#include "callbacks_entity.h"
#include "carryable_actor_data.h"
#include "drache_ships.h"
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
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "world_functions.h"
#include "servbot_common_collision.h"

/* 0x800ECDCC */
void Servbot_Common_FallAfterThrow(Actor *self)
{
    uint32_t landed;
    EntityStats *stats;
    CarryableActorData *data = PIG_DATA(self);
    stats = g_entityStats[self->type];
    if ((PIG_DATA(self)->parentData.collision.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        data->moodData.behavior.landed = 1;
        if (0 <= self->life) {
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            self->life = -1;
            data->animationStartFrameData.animation.animationStartFrame |= SERVBOT_COMMON_NO_HIT_SPHERE;
        }
    }
    landed = FallAndBounceOnGround(self, self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (0 <= self->life) {
                if (AddEntityLife(self, -(int)stats->hitRadiusData.hitReputationCost) != 0) {
                    AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                             self->position.components.y.parts.units,
                                             self->position.components.z.parts.units);
                }
            }
            self->subPhase++;
        } else {
            ENTITY_START_STATE(self, 1);
            self->step = 3;
            self->airborne = 0;
            data->animationStartFrameData.animation.animationStartFrame &= 0xf7;
        }
    }
    Servbot_Common_MoveWithCollision(self);
}

/* 0x800EB658 */
void Servbot_Common_Init(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    Actor *actor;
    EntityStats *stats;
    uint32_t i;
    int liveActors;
    int life;
    if (AttachEntityModelDefault(self) == 0) {
        if ((self->variant & 0x7f) == 3)
            *self->spawn.removedFlag = 1;
        RemoveActor(self);
        return;
    }
    if (self->variant & 0x80) {
        liveActors = g_actorLiveMask;
        i = 23;
        actor = g_actors;
        do {
            if (liveActors < 0 && actor->type == 0xb && actor->index != self->index) {
                if ((self->variant & 0x7f) == 3)
                    *self->spawn.removedFlag = 1;
                RemoveActor(self);
                return;
            }
            liveActors <<= 1;
            actor++;
        } while (i-- > 0);
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_servbotCommonCollisionShape;
    self->extraCollisionShapes = g_servbotCommonExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->scale.z = 563;
    self->scale.y = 563;
    self->scale.x = 563;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->moodData.behavior.offScreenTimer = 90;
    ENTITY_START_STATE(self, 1);
    switch (self->variant & 0x7f) {
        case 0:
        case 3:
            self->velocity.y = -768;
            self->velocity.z = -256;
            self->rotation.heading = NEXT_RANDOM2() & 0xff;
            self->rotation.heading <<= 4;
            break;
        case 1:
            self->step = 13;
            break;
        case 2:
            break;
    }
}

CollisionShape g_servbotCommonCollisionShape = {
    -16, 16, -64, 0, -16, 16,
};
