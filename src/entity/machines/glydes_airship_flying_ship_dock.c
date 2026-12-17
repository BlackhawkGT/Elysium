#include "collision_shape.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800EC734 */
void GlydesAirship_NinoRoof_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->animation = g_glydesAirshipNinoRoofAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_glydesAirshipNinoRoofCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 2:
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 31);
            self->previousAnimation = self->animation;
            break;
        case 4:
            self->acceleration.y = -1;
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0C4C */
void GlydesAirship_FlyingShipDock_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->animation = g_glydesAirshipFlyingShipDockAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life << 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_glydesAirshipFlyingShipDockCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC86C */
void GlydesAirship_NinoRoof_FireRippleBeam(Actor *self)
{
    Unit *effect;
    EventScene *scene = &g_eventScene;
    ResidualVector headingVectorXZ;
    headingVectorXZ = MakeHeadingVectorXZ(self->rotation.heading, 704);
    switch (scene->cueTime) {
        case 15:
            self->animation = 1;
            break;
        case 50:
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 0x16;
                effect->variant = 1;
                effect->position.x = self->position.components.x.parts.units + headingVectorXZ.x;
                effect->position.y = self->position.components.y.parts.units - 64;
                effect->position.z = self->position.components.z.parts.units + headingVectorXZ.z;
            }
            break;
    }
    if (scene->cueTime > 50) {
        effect = CreateStageUnit();
        if (effect != 0) {
            effect->flags = 1;
            effect->type = 0x16;
            effect->variant = 2;
            effect->position.x = self->position.components.x.parts.units + headingVectorXZ.x;
            effect->position.y = self->position.components.y.parts.units - 64;
            effect->position.z = self->position.components.z.parts.units + headingVectorXZ.z;
        }
    }
}

/* 0x800F0D4C */
void GlydesAirship_FlyingShipDock_FlyForwardFast(Actor *self)
{
    MoveEntityLocal((EntityBody *)self, 0, 0, -256);
}

/* 0x800F0D74 */
void GlydesAirship_FlyingShipDock_FlyForwardSlowly(Actor *self)
{
    MoveEntityLocal((EntityBody *)self, 0, 0, -64);
}

/* 0x800ECED0 */
void GlydesAirship_NinoRoof_BobUpAndDown(Actor *self)
{
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 32) {
        self->velocity.y = 32;
        self->acceleration.y = -1;
    }
    if (self->velocity.y < -32) {
        self->velocity.y = -32;
        self->acceleration.y = 1;
    }
    self->position.components.y.value += self->velocity.y * 4096;
}

/* 0x80107170 */
CollisionShape g_glydesAirshipFlyingShipDockCollisionShape = { -16, 16, -64, 0, -16, 16 };

#include "player.h"
#include "struct_copies.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity_helpers.h"
#include "entity_variant_dispatch.h"
#include "state_tables.h"

extern void (*g_glydesAirshipFlyingShipDockStates[])(Actor *self);

/* 0x800F0B68 */
void UpdateGlydesAirship_FlyingShipDock(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t airborne;
    uint8_t onEntity;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    airborne = self->airborne;
    onEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = airborne;
    self->wasOnEntity = onEntity;
    g_glydesAirshipFlyingShipDockStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

extern ActorFunc g_glydesAirshipFlyingShipDockVariants[];

/* 0x800F0D10 */
void GlydesAirship_FlyingShipDock_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_glydesAirshipFlyingShipDockVariants, variant)(self);
}

extern ActorFunc g_glydesAirshipNinoRoofVariants[];

/* 0x800EC828 */
void GlydesAirship_NinoRoof_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_glydesAirshipNinoRoofVariants, variant)(self);
}

extern void (*g_glydesAirshipNinoRoofStates[])(Actor *self);

/* 0x800EC650 */
void UpdateGlydesAirship_NinoRoof(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t airborne;
    uint8_t onEntity;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    airborne = self->airborne;
    onEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = airborne;
    self->wasOnEntity = onEntity;
    g_glydesAirshipNinoRoofStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}
