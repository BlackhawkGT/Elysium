#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "entity_variant_dispatch.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "kimotoma_c_prop_steps.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_props.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

extern ModelFunc g_kimotomaCPropsLiftSteps[5];

extern ModelFunc g_kimotomaCPropsVariants[];

extern ModelFunc g_kimotomaCPropsStates[];

/* 0x800EC85C */
void KimotomaCProps_StartLiftSteps(Model *self)
{
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EC8C0 */
void KimotomaCProps_WaitForLift(Model *self)
{
    PropData *data = PROP_DATA(self);
    if (self->phase == 0) {
        data->liftFlagsData.lift.liftFlags = 0;
        ENTITY_START_PHASE(self, 1);
    }
    KimotomaCProps_CheckLifted(self, data);
}

/* 0x800EC4FC */
void KimotomaCProps_Init(Model *self)
{
    EntityStats *stats;
    int life;
    int startLife;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    life = VariantStatsOf(self->type)->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = g_kimotomaCPropsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    switch (self->variant) {
        case 0:
            break;
        case 1:
            if (IsGameFlagSet(FLAG_KIMOTOMA_D_ENTERED) != 0) {
                self->rotation.roll = ANGLE_270;
            }
            break;
        case 2:
            stats = VariantStatsOf(self->type);
            startLife = stats->life;
            self->maxLife = startLife;
            self->life = startLife;
            self->flags |= ENTITY_VISIBLE;
            self->collisionShape = g_kimotomaCPropsCollisionShape;
            self->extraCollisionShapes = g_kimotomaCPropsExtraCollisionShapes;
            self->extraCollisionShapeCount = 2;
            break;
    }
    self->wasOnEntity = self->onEntity;
}

/* 0x800EC680 */
void KimotomaCProps_RunLiftableSteps(Model *self)
{
    PropData *data;
    int liftFlags;
    uint32_t hit;
    int damage;
    int sound;
    short center[3];
    data = PROP_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        sound = SOUND_ENEMY_HIT;
        if ((hit & HIT_HEAVY) != 0) {
            sound = SOUND_ENEMY_HIT_HARD;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(sound, &self->position.coordinates);
        if (AddEntityLife(self, -damage) != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_kimotomaCPropsLiftSteps[self->step](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->wasOnEntity = self->onEntity;
        data->hit.flags = 0;
        data->hit.x = self->position.components.x.parts.units;
        data->hit.z = self->position.components.z.parts.units;
        liftFlags = data->liftFlagsData.lift.liftFlags;
        if ((liftFlags & 1) == 0) {
            center[0] = self->position.components.x.parts.units;
            center[1] = self->position.components.y.parts.units - 90;
            center[2] = self->position.components.z.parts.units;
            if ((liftFlags & 2) == 0) {
                hit = ((liftFlags & 4) != 0) * HIT_NO_LOCK_ON;
                AddHitSphere(center, &data->hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x18)),
                             hit | HIT_NO_DANGER_WARNING | HIT_BODY);
                QueueCollisionProbe(self, 1, -1, 0);
                return;
            }
            AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200018),
                         g_entityVariantStats[self->type]->contactDamage | (HIT_NO_DANGER_WARNING | HIT_FROM_PLAYER));
            QueueCollisionBody(self);
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
}

/* 0x800EC63C */
void KimotomaCProps_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_kimotomaCPropsVariants, variant)(self);
}

/* 0x800EC480 */
void UpdateKimotomaCProps(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_kimotomaCPropsStates[self->state](self);
}

/* 0x800EC8FC */
void KimotomaCProps_HeldByPlayer(Model *self)
{
    int release;
    LongVector orientation;
    PropData *data = PROP_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        data->liftFlagsData.lift.liftFlags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation, 0, -256, -768);
            self->velocity.x = 0;
            self->velocity.y = orientation.y;
            self->velocity.z = orientation.z;
            data->liftFlagsData.lift.liftFlags = 2;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->liftFlagsData.lift.liftFlags = 0;
        }
        self->acceleration.y = 64;
        {
            uint16_t playerHeading = player->rotation.heading;
            self->rotation.heading = playerHeading;
            self->moveHeading = playerHeading;
        }
        self->airborne = 1;
        self->entityCollision = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        FallStagePropUntilHit(self);
    }
}

/* 0x800EC86C */
void KimotomaCProps_CheckLifted(Model *self, PropData *data)
{
    int lifted;
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        self->step = 2;
        data->liftFlagsData.lift.liftFlags |= 1;
        self->onEntity = 0;
    }
}
