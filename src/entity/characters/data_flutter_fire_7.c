#include "data_flutter_fire.h"
#include "data_flutter_work.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "struct_copies.h"

/* 0x800E9574 */
void Data_FlutterFire_SetHitSphere(Actor *self)
{
    uint32_t attackKind;
    uint32_t damage;
    uint32_t hitClass;
    uint32_t noLockOn;
    g_dataFlutterFireData->hit.x = self->previousPosition.x.parts.units;
    g_dataFlutterFireData->hit.z = self->previousPosition.z.parts.units;
    g_dataFlutterFireData->hit.flags = 0;
    dataHitSphereOffset = RotateVectorYXZ(&self->rotation, 0, -512, 0);
    dataHitSpherePosition.x = (short)(dataHitSphereOffset.x >> 16) + self->position.components.x.parts.units;
    dataHitSpherePosition.y = (short)(dataHitSphereOffset.y >> 16) + self->position.components.y.parts.units;
    dataHitSpherePosition.z = (short)(dataHitSphereOffset.z >> 16) + self->position.components.z.parts.units;
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) != 0) {
        damage = 16;
        hitClass = HIT_CLASS_ENEMY;
        noLockOn = 0;
        attackKind = HIT_KNOCKDOWN | HIT_BODY;
    } else {
        damage = 0;
        hitClass = 0x200000;
        noLockOn = HIT_NO_LOCK_ON;
        attackKind = 0x40000;
    }
    AddHitSphere(&dataHitSpherePosition.x, &g_dataFlutterFireData->hit,
                 (uint32_t)self->index << 24 | hitClass | noLockOn | 8, attackKind | HIT_NO_DANGER_WARNING | damage);
}
