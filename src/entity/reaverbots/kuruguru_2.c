#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_kuruguru.h"
#include "kuruguru_helpers.h"
#include "kuruguru_steps.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "camera_orbit.h"

/* 0x800EE948 */
int Kuruguru_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    uint32_t damageTaken;
    KuruguruData *data = KURUGURU_DATA(self);
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        if ((data->status & KURUGURU_ATTACKING) != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                return 0;
            }
            data->status &= ~KURUGURU_ATTACKING;
        } else if ((data->status & KURUGURU_IGNORES_DAMAGE) != 0) {
            return 0;
        }
        if ((data->flags & KURUGURU_ROLLED_UP) != 0) {
            data->moveHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if (AddEntityLife(self, -damage) != 0) {
                ENTITY_START_STATE(self, 3);
                return -1;
            }
            data->armor -= damage;
            if (data->armor > 0 && (hit & HIT_HEAVY) == 0) {
                return 0;
            }
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            data->flags &= ~KURUGURU_ROLLED_UP;
            data->armor = 0x43;
            if ((hit & HIT_HEAVY) != 0) {
                data->hurt |= KURUGURU_HEAVY_HIT;
            } else {
                data->hurt &= ~KURUGURU_HEAVY_HIT;
            }
        } else {
            damageTaken = 0;
            if ((data->hurt & KURUGURU_FLINCHED) != 0) {
                if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
                    data->moveHeading = data->hitHeading;
                    self->tint = ENTITY_TINT_FLASH;
                    self->step = 12;
                    ENTITY_RESET_PHASE(self);
                    damageTaken = damage;
                }
                if ((hit & HIT_STRENGTH_RESULT) != 0) {
                    data->moveHeading = data->hitHeading;
                    self->tint = ENTITY_TINT_FLASH;
                    if ((hit & 0x4000000) != 0) {
                        self->step = 13;
                        ENTITY_RESET_PHASE(self);
                    } else if ((hit & 0x2000000) != 0) {
                        self->step = 14;
                        ENTITY_RESET_PHASE(self);
                    }
                    damageTaken = damage;
                }
            } else {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                data->hurt |= KURUGURU_FLINCHED;
                damageTaken = damage;
            }
            data->armor -= damageTaken;
            if (data->armor > 0 && (hit & HIT_HEAVY) == 0) {
                return 0;
            }
            self->step = 9;
            ENTITY_RESET_PHASE(self);
            data->flags |= KURUGURU_ROLLED_UP;
            data->armor = 0x43;
            if ((hit & HIT_HEAVY) != 0) {
                data->hurt |= KURUGURU_HEAVY_HIT;
            } else {
                data->hurt &= ~KURUGURU_HEAVY_HIT;
            }
        }
    }
    return 0;
}

/* 0x800EB70C */
int Kuruguru_MoveWithCollision(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    uint32_t collision;
    int floorHeight;
    uint32_t value;
    short sineOffset;
    short cosineOffset;
    data->contactData.contact = 0;
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contactData.contact |= KURUGURU_HIT_FLOOR_OR_CEILING;
        }
        if ((data->status & KURUGURU_BOUNCES) != 0) {
            if (ReflectAnglesOnCollision(&self->rotation, collision) != 0) {
                data->contactData.contact |= KURUGURU_LANDED;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
            }
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    data->floorHeightData.floorHeight = floorHeight;
    if ((signed char)self->airborne == 0) {
        if (floorHeight - self->position.components.y.parts.units > 16) {
            data->contactData.contact |= KURUGURU_OFF_LEDGE;
            return 1;
        }
        self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
    } else if ((data->status & KURUGURU_BOUNCES) == 0) {
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
            data->contactData.contact |= KURUGURU_LANDED;
        }
    } else {
        value = rcossin_tbl[(self->rotation.pitch & ANGLE_MASK) * 2] * 80;
        sineOffset = ((int)value < 0 ? -value : value) >> 12;
        if ((uint16_t)((self->rotation.pitch & ANGLE_MASK) - ANGLE_90) < ANGLE_180) {
            value = COS_AT((self->rotation.pitch & ANGLE_MASK) * 4) * 104;
            cosineOffset = ((int)value < 0 ? -value : value) >> 12;
        } else {
            value = COS_AT((self->rotation.pitch & ANGLE_MASK) * 4) * 24;
            cosineOffset = ((int)value < 0 ? value : -value) >> 12;
        }
        if (data->floorHeightData.floorHeight < self->position.components.y.parts.units + sineOffset + cosineOffset) {
            self->position.components.y.parts.units = data->floorHeightData.floorHeightLow - sineOffset - cosineOffset;
            data->contactData.contact |= KURUGURU_LANDED;
        }
    }
    return 0;
}
