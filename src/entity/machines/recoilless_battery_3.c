#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "game_macros.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "random.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"
#include "entity_stats.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F1CF0 */
void RecoillessBattery_FireShells(Actor *self)
{
    ArcVelocity sv;
    EntityPosition muzzle;
    EntityPosition target;
    SceneObject *spawnedObject;
    Unit *spawnedUnit;
    int heading;
    int32_t targetZ;
    RecoillessBatteryData *data;
    EntityBody *player = &g_playerEntity;
    data = RECOILLESS_BATTERY_DATA(self);
    switch (self->phase) {
        case 0:
            self->subPhase = 3;
            data->aimHeight = 64;
            self->phase = 1;
        case 1:
            sv.x = 0;
            sv.y = -220;
            sv.z = -128;
            TransformPointByModelPart(self, 2, &sv, &sv);
            muzzle.x.value = (uint32_t)sv.x << 16;
            muzzle.y.value = (uint32_t)sv.y << 16;
            muzzle.z.value = (uint32_t)sv.z << 16;
            if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) > 256) {
                target.x.value = player->position.components.x.value;
                targetZ = player->position.components.z.value;
            } else {
                heading = self->rotation.heading + data->gunTurn;
                target.x.value = self->position.components.x.value +
                                 ((uint32_t) * (rcossin_tbl + (heading & ANGLE_MASK) * 2 + 1) << 12);
                targetZ = self->position.components.z.value + ((uint32_t)rcossin_tbl[(heading & ANGLE_MASK) * 2] << 12);
            }
            target.z.value = targetZ;
            target.y.parts.units = player->position.components.y.parts.units + data->aimHeight;
            spawnedObject = CreateStageObject();
            if (spawnedObject != 0) {
                spawnedObject->flags = 1;
                spawnedObject->type = 7;
                spawnedObject->subtype = 0;
                spawnedObject->variant = 0;
                spawnedObject->position.coordinates = muzzle;
                sv = CalcArcVelocityAtAngle(&muzzle, &target, -384, 64, 2500);
                spawnedObject->velocity.x = 0;
                spawnedObject->velocity.y = sv.y;
                spawnedObject->velocity.z = -sv.z;
                spawnedObject->sizeGrowthData.blastSize = 64;
                spawnedObject->rotation.roll = 0;
                spawnedObject->rotation.pitch = 0;
                spawnedObject->rotation.heading = self->rotation.heading + data->gunTurn;
                spawnedObject->moveHeading = 32;
                spawnedObject->acceleration.y = 64;
                spawnedObject->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
                spawnedObject->spawn.values.spawnValue2 = 0xad;
                spawnedUnit = CreateCommonUnit();
                if (spawnedUnit != 0) {
                    spawnedUnit->flags = 3;
                    spawnedUnit->type = 0;
                    spawnedUnit->variant = 3;
                    spawnedUnit->spawnFlags |= 2;
                    spawnedUnit->position.x = muzzle.x.parts.units;
                    spawnedUnit->position.y = muzzle.y.parts.units;
                    spawnedUnit->position.z = muzzle.z.parts.units;
                    spawnedUnit->spawn.values.spawnValue = 192;
                }
            }
            self->phase = 2;
            data->timer = 10;
            break;
        case 2:
            if (--data->timer == 0) {
                self->phase = 1;
                data->aimHeight -= 64;
                if (--self->subPhase == 0) {
                    self->phase = 3;
                    data->timer = 30;
                }
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) > 2500) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}
