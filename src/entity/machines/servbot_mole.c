#include "frame_counter.h"
#include "entity_helpers.h"
#include "servbot_mole_states.h"
#include "game_macros.h"
#include "random.h"
#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "collision_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "rush_mammoo_update.h"


/* 0x800F4BC4 */
void ServbotMole_Init(Actor *self)
{
    uint16_t life;
    int result;

    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 48;
    self->collisionShape = &g_servbotMoleCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    g_servbotMoleData->statusData.status = 1;
    result = GetEntityFloorHeight(self);
    self->position.components.y.value = (result + 256) * 0x10000;
    self->rotation.pitch = -ANGLE_90;
    *(signed char *)&self->parts[0].display |= PART_HIDDEN;
    *(signed char *)&self->parts[2].display |= PART_HIDDEN;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6348 */
void ServbotMole_SpawnFloorEffect(Actor *self)
{
    Unit *dust;
    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, 64);
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 7;
        dust->position.x = self->position.components.x.parts.units + (short)g_workPoint.result.x << g_mapScaleShift;
        dust->position.y = GetEntityFloorHeight((EntityBody *)self);
        dust->position.z = self->position.components.z.parts.units + (short)g_workPoint.result.z << g_mapScaleShift;
        dust->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 128;
    }
}

/* 0x800F4ACC */
void UpdateServbotMole(Actor *self)
{
    EntityPosition *position;
    g_servbotMoleData = (ServbotMoleData *)&self->data;
    position = &self->position.coordinates;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_servbotMoleData->headingToPlayer = (short)GetHeadingTo(&g_player.position.coordinates, position);
    g_servbotMoleData->playerDistance = GetDistanceXZ(position, &g_player.position.coordinates);
    g_servbotMoleStates[self->state](self);
}

/* 0x800F4CDC */
void ServbotMole_RunStep(Actor *self)
{
    if (ServbotMole_TakeHit(self) == 0xffffffff) {
        g_servbotMoleData->statusData.status |= 1;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
    UpdateOffscreenFlag(self, 0);
    g_servbotMoleSteps[self->step](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].roll += g_frameCounter << 6;
    UpdateAnimationRootTransform(self);
    if ((g_servbotMoleData->statusData.status & 1) == 0) {
        ServbotMole_SetHitSphere(self, 0);
        return;
    }
    g_servbotMoleData->hit.flags = 0;
}

/* 0x800F4FC4 */
void ServbotMole_WaitAfterSurfacing(Actor *self)
{
    if (self->phase == 0 && --g_servbotMoleData->timer == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    SpawnAnimatedSpriteAtRandomGroundSpot(self);
}

/* 0x80101224 */
ActorFunc g_servbotMoleStates[3] = { ServbotMole_Init, ServbotMole_RunStep, RemoveActorState };

/* 0x80101258 */
CollisionShape g_servbotMoleCollisionShape = { -80, 80, -128, 0, -80, 80 };

/* 0x800F60D4 */
uint32_t ServbotMole_StickToFloor(Actor *self, uint32_t collisionGroups)
{
    int floorHeight;
    int collision;
    self->mapCollision = 0;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups);
            self->mapCollision = collision;
            if (collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            return 1;
        }
    } else {
        /* The game passes no collision groups here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        self->mapCollision = collision;
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
        }
        return 2;
    }
    return 0;
}
