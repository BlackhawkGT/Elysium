#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "sukaritt.h"
#include "sukaritt_callbacks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F35B0 */
void Sukaritt_FallAfterThrow(Actor *self)
{
    int landed;
    SukarittData *data = (SukarittData *)&self->data;
    if ((data->hit.flags & HIT_BODY) != 0 && (self->rotation.heading += ANGLE_180, self->life >= 0)) {
        self->life = 65535;
        data->status |= 1;
    }
    landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading + ANGLE_180);
    if (landed != 0) {
        if (self->subPhase == 0) {
            ++self->subPhase;
            self->animation = 6;
            self->airborne = 1;
            data->status &= ~SUKARITT_THROWN;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (self->life >= 0) {
                ENTITY_START_STATE(self, 0x401);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Sukaritt_MoveWithCollision(self);
}

/* 0x800F3790 */
uint32_t Sukaritt_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    SukarittData *data = SUKARITT_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        collision = collision | self->entityCollision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & 0x300) != 0) {
            data->contact |= SUKARITT_CONTACT_WALL_X;
        }
        if ((collision & 0xc00) != 0) {
            data->contact |= SUKARITT_CONTACT_WALL_Z;
        }
        if ((data->status & SUKARITT_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= SUKARITT_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= SUKARITT_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0 && self->onEntity == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if ((data->status & SUKARITT_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800F2680 */
int Sukaritt_FindHighestModelBelow(Actor *self)
{
    int found;
    uint8_t *model;
    int i;
    int best;
    model = (uint8_t *)&g_models[63];
    i = 64;
    found = 0;
    best = -1;
    do {
        if ((signed char)((Model *)model)->flags != 0 && ((Model *)model)->type == 0 &&
            (((Model *)model)->spawnFlags & 8) == 0 && (signed char)((Model *)model)->airborne == 0) {
            if (best < (signed char)((Model *)model)->spawn.settings.spawnSetting2) {
                if (((Model *)model)->position.components.y.parts.units <= self->position.components.y.parts.units &&
                    ((Model *)model)->position.components.y.parts.units >=
                        self->position.components.y.parts.units - 32) {
                    best = (signed char)((Model *)model)->spawn.settings.spawnSetting2;
                    found = i;
                }
            }
        }
        model -= sizeof(Model);
        i--;
    } while (i != 0);
    return found;
}

/* 0x800F36A4 */
int Sukaritt_TakeDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int damageTaken;
    SukarittData *data = (SukarittData *)&self->data;
    hit = SUKARITT_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((hit & (HIT_HEAVY | HIT_KNOCKDOWN)) != 0) {
            data->savedHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if ((signed char)self->airborne != 0) {
                self->step = 7;
            } else {
                self->step = 6;
            }
            ENTITY_RESET_PHASE(self);
            damageTaken = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->savedHeading = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            damageTaken = damage;
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}

/* 0x800F395C */
void Sukaritt_RunMoveSequence(Actor *self)
{
    PaddedShortVector position;
    SukarittData *data;
    data = SUKARITT_DATA(self);
    if (self->variant == 0) {
        switch (data->sequenceStep) {
            case 0:
                self->animation = 0;
                data->sweepAngle = ANGLE_270;
                data->startHeading = self->rotation.heading + ANGLE_90;
                data->testX = self->position.components.x.parts.units;
                data->testZ = self->position.components.z.parts.units;
                data->extra.timer = 64;
                data->sequenceStep++;
            case 1:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->startHeading, 0, 0, -4000);
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + (data->startHeading - ANGLE_90), 0, 0,
                                           -4000);
                data->sweepAngle += 64;
                if (--data->extra.timer == 0) {
                    data->extra.timer = 64;
                    data->sequenceStep++;
                    data->startHeading += ANGLE_180;
                    data->sweepAngle = ANGLE_90;
                }
                break;
            case 2:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->startHeading, 0, 0, -4000);
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + (data->startHeading - ANGLE_270), 0, 0,
                                           -4000);
                data->sweepAngle -= 64;
                if (--data->extra.timer == 0) {
                    data->extra.timer = 64;
                    data->sequenceStep--;
                    data->startHeading += ANGLE_180;
                    data->sweepAngle = ANGLE_270;
                }
                break;
        }
    } else {
        switch (data->sequenceStep) {
            case 0:
                position.x = self->position.components.x.parts.units;
                position.z = self->position.components.z.parts.units;
                MoveShortPositionAtHeading(&position.x, self->rotation.heading, 0, 0, -2000);
                data->testX = position.x;
                data->testZ = position.z;
                data->startHeading = self->rotation.heading;
                data->sweepAngle = ANGLE_180;
                self->animation = 0;
                data->sequenceStep++;
            case 1:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + data->startHeading, 0, 0, -2000);
                data->sweepAngle += 128;
                break;
        }
    }
    self->position.components.x.parts.units = position.x;
    self->position.components.z.parts.units = position.z;
}
