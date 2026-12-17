#include "ps1_libc.h"
#include "entity_allocators.h"

#include "ps1_libgte.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_records.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "object_model_numbers.h"
#include "state_tables.h"
#include "scene_entity_functions.h"
#include "rotating_ice_blade_shards.h"
#include "player_views.h"
#include "player.h"
#include "map_piece.h"
#include "geetz_wingtip_trail_work.h"
#include "game_macros.h"
#include "game_globals.h"
#include "drache_ships.h"
#include "common_unit_work.h"
#include "callbacks_entity.h"
#include "callbacks.h"
#include "angles.h"
#include "libgte.h"

/* 0x800F9A84 */
void RotatingIceBlades_AddHitCapsule(Model *self, int horizontal, int vertical)
{
    ShortVector start;
    ShortVector end;
    start.x = self->position.components.x.parts.units;
    start.y = self->position.components.y.parts.units;
    start.z = self->position.components.z.parts.units;
    MoveShortPositionAtHeading(&start.x, self->rotation.heading, horizontal, vertical, 0);
    end.x = self->position.components.x.parts.units;
    end.y = self->position.components.y.parts.units;
    end.z = self->position.components.z.parts.units;
    MoveShortPositionAtHeading(&end.x, self->rotation.heading, -horizontal, -vertical, 0);
    AddHitCapsule(&start.x, 8, &end.x, 8, &ROTATING_ICE_BLADES_DATA(self)->hit,
                  ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x403000), (HIT_ARMOR | 8));
}

/* 0x800F9CAC */
void RotatingIceBlades_StartRemoval(Model *self)
{
    ENTITY_START_STATE(self, 3);
}

/* 0x800F922C */
void RotatingIceBlades_Init(Model *self)
{
    Model *blade;
    uint32_t i;
    uint32_t matrix[8]; /* A MATRIX, set to identity a word at a time. */
    PaddedShortVector in;
    PaddedShortVector out;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = &g_rotatingIceBladesCollisionShapes[self->variant * 6];
    ZeroWordRange(&ROTATING_ICE_BLADES_DATA(self)->activeBlades, &ROTATING_ICE_BLADES_DATA(self)->hit.x);
    switch (self->variant) {
        case 0:
            if (AttachEntityModelVariant(self, g_rotatingIceBladesModels) == 0) {
                RemoveModel(self);
                return;
            }
            self->flags |= ENTITY_VISIBLE;
            self->position.components.y.parts.units -= 256;
            self->rotation.heading &= ANGLE_90;
            blade = CreateStageModel();
            if (blade != 0) {
                blade->flags = 1;
                blade->type = self->type;
                blade->subtype = self->subtype;
                blade->variant = 2;
                blade->spawn.settings.spawnSetting4 = 0;
                blade->position = self->position;
                COPY_FACING(blade->rotation, self->rotation);
                ROTATING_ICE_BLADES_DATA(blade)->hub = self;
            }
            for (i = 0; i < 4; i++) {
                blade = CreateStageModel();
                if (blade != 0) {
                    blade->flags = 1;
                    blade->type = self->type;
                    blade->subtype = self->subtype;
                    blade->variant = 1;
                    blade->spawn.settings.spawnSetting4 = i;
                    blade->position = self->position;
                    COPY_FACING(blade->rotation, self->rotation);
                    blade->rotation.roll += i << 10;
                    ROTATING_ICE_BLADES_DATA(blade)->hub = self;
                }
            }
            ENTITY_START_STATE(self, 1);
            return;
        case 1:
            if (AttachEntityModelVariant(self, g_rotatingIceBladesModel) == 0) {
                RemoveModel(self);
                return;
            }
            self->flags |= ENTITY_VISIBLE;
            self->life = 40;
            self->maxLife = 40;
            break;
        case 2:
            if (AttachEntityModelVariant(self, g_rotatingIceBladesModel) == 0) {
                RemoveModel(self);
                return;
            }
            self->flags &= ~ENTITY_VISIBLE;
            break;
        case 3:
            if (AttachEntityModelVariant(self,
                                         g_rotatingIceBladesModels + g_rotatingIceBladesShardModels[rand() & 7]) == 0) {
                RemoveModel(self);
                return;
            }
            self->flags |= ENTITY_VISIBLE;
            matrix[0] = 4096;
            matrix[1] = 0;
            matrix[2] = 4096;
            matrix[3] = 0;
            matrix[4] = 4096;
            matrix[5] = 0;
            matrix[6] = 0;
            matrix[7] = 0;
            RotMatrixZ(self->rotation.roll, (MATRIX *)matrix);
            i = (signed char)self->spawn.settings.spawnSetting * 2;
            in.x = ((int16_t *)g_rotatingIceBladesShardSpots)[i];
            i++;
            in.y = ((int16_t *)g_rotatingIceBladesShardSpots)[i];
            in.z = 0;
            ApplyMatrixSV((MATRIX *)matrix, &in, &out);
            if ((short)(self->rotation.heading & 0x400) == 0) {
                self->position.components.x.parts.units += out.x;
                self->position.components.y.parts.units += out.y;
            } else {
                self->position.components.z.parts.units -= out.x;
                self->position.components.y.parts.units += out.y;
            }
            i = rand();
            self->rotation.roll = (i & 0xff) << 4;
            self->velocity.y = 0;
            break;
        default:
            self->flags |= ENTITY_VISIBLE;
            break;
    }
    ENTITY_START_STATE(self, 1);
}
