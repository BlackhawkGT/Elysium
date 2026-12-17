#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "struct_copies.h"
#include "glyde_missile_tables.h"
#include "actor_state_views.h"
#include "flag_names.h"
#include "hit_record.h"
#include "player.h"
#include "entity_animation_functions.h"

/* 0x800F6D6C */
void UpdateGlydeMissile_CalincaTundra(Model *self)
{
    uint32_t thrownDamage;
    LongVector riderSpot;
    PaddedShortVector center;
    EntityStats *stats;
    EntityRotation *rotation;
    Actor *servbot;
    GlydeMissileData *data;
    int hitOptions;
    thrownDamage = (g_entityStats[0x7a]->life << 6) / 3;
    thrownDamage /= 4;
    stats = &g_entityVariantStats[self->type][self->statsRow];
    data = (GlydeMissileData *)&self->data;
    rotation = &self->rotation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeMissileCalincaTundraStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        if (self->spawn.owner != NO_OWNER) {
            servbot = (Actor *)self->spawn.owner;
            riderSpot = RotateVectorYXZ(rotation, 0, 0, 0);
            servbot->position.coordinates.x.value = self->position.coordinates.x.value + riderSpot.x;
            servbot->position.coordinates.y.value = self->position.coordinates.y.value + riderSpot.y;
            servbot->position.coordinates.z.value = self->position.coordinates.z.value + riderSpot.z;
            servbot->rotation.heading = self->rotation.heading;
            servbot->rotation.pitch = rotation->pitch;
            if (servbot->animation == servbot->previousAnimation) {
                StepPrimaryAnimation(servbot);
            }
        }
    } else {
        if (self->spawn.owner != NO_OWNER) {
            RemoveActor(self->spawn.owner);
        }
        servbot = CreateActor();
        if (servbot != 0) {
            servbot->flags = 1;
            servbot->type = 0xb;
            servbot->variant = 1;
            servbot->spawnFlags |= 2;
            servbot->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            servbot->spawn.settings.spawnSetting = self->index;
            servbot->spawn.values.spawnValue2 = 0x20;
            riderSpot = RotateVectorYXZ(rotation, 0, 0, 0);
            servbot->position.coordinates.x.value = self->position.coordinates.x.value + riderSpot.x;
            servbot->position.coordinates.y.value = self->position.coordinates.y.value + riderSpot.y;
            servbot->position.coordinates.z.value = self->position.coordinates.z.value + riderSpot.z;
            servbot->rotation.heading = self->rotation.heading;
            servbot->rotation.pitch = rotation->pitch;
        }
    }
    if (self->flags & ENTITY_ACTIVE) {
        hitOptions = data->status;
        center.x = self->position.coordinates.x.parts.units;
        center.y = self->position.coordinates.y.parts.units;
        center.z = self->position.coordinates.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if (!(hitOptions & 2)) {
            if (!(hitOptions & 1)) {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | 0x400010,
                             stats->contactDamage | (HIT_BODY | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200010),
                             thrownDamage | HIT_FROM_PLAYER);
            }
        }
        if (ACTOR_STATE_DATA(self)->state.stateAndStep != 2) {
            AddShadow((EntityBody *)self, 32, 256, 0);
        }
    }
}
