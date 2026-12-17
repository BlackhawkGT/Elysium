#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "mammoo.h"
#include "mammoo_hit_spheres.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"
#include "collision_functions.h"
#include "mammoo_effects.h"
#include "entity_allocators.h"

/* 0x800F0888 */
int Mammoo_PickHeadingByPosition(Actor *self)
{
    int x;
    int z;
    x = self->position.components.x.parts.units;
    z = self->position.components.z.parts.units;
    if (x > 1792) {
        if (x < 2304) {
            if ((unsigned)(z + 1792) > 3584) {
                return ANGLE_90;
            }
        } else {
            if (z > 1792) {
                return 0;
            }
            if (z < -1792) {
                return ANGLE_180;
            }
        }
    } else if (x < -1792) {
        if (x < -2304) {
            if (z > 1792) {
                return 0;
            }
        } else if (z > 1792) {
            return ANGLE_270;
        }
    }
    return -1;
}

/* 0x800F036C */
void Mammoo_SetHitSphere(Actor *self, uint32_t counter)
{
    MammooData *data;
    uint32_t hitKind;
    data = (MammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    hitKind = g_entityStats[self->type][self->subtype].contactDamage | (HIT_KNOCKDOWN | HIT_ARMOR);
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 160;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &data->hit,
                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY | 0x40), hitKind);
}

/* 0x800F025C */
int Mammoo_CalincaRuinsPits_StickToFloor(Actor *self, int collisionGroups)
{
    MammooData *data = MAMMOO_DATA(self);
    int floorHeight;
    int collision;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->work.pits.status |= MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->work.pits.status &= ~MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

/* 0x800F0B00 */
void Mammoo_SpawnDebrisChunk(Actor *self, uint16_t angle, uint8_t big)
{
    Model *debris;
    int size;

    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, ((g_randomSeed >> 12) & 0x1f) + 256);
    debris = CreateStageModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 0x20;
        debris->spawnFlags |= 2;
        debris->variant = (g_randomSeed >> 17) & 1;
        debris->position.components.x.value = (self->position.components.x.parts.units + g_workPoint.parts.x) << 16;
        debris->position.components.z.value = (self->position.components.z.parts.units + g_workPoint.parts.z) << 16;
        debris->velocity.y = -2048 - ((g_randomSeed >> 18) & 0x3ff);
        debris->velocity.z = -256 - (NEXT_RANDOM2() & 0x1ff);
        if (big) {
            size = ((g_randomSeed >> 9) & 0x7ff) + 4096;
            debris->scale.z = size;
            debris->scale.y = size;
            debris->scale.x = size;
        } else {
            size = ((g_randomSeed >> 9) & 0x1ff) + 1024;
            debris->scale.z = size;
            debris->scale.y = size;
            debris->scale.x = size;
        }
        NEXT_RANDOM2();
        debris->position.components.y.value =
            (self->position.components.y.parts.units - (g_randomSeed & 0x3f) - (debris->scale.x >> 6)) << 16;
        debris->acceleration.y = 192;
        debris->rotation.heading = angle & ANGLE_MASK;
    }
}
