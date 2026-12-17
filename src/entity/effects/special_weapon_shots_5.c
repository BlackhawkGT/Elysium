#include "entity.h"
#include "machine_gun_arm_updates.h"
#include "game_functions.h"

/* 0x8010A004 */
void UpdateMachineGunArmShot(Effect *self)
{
    PlayerWeaponData *weaponData;
    int result;

    weaponData = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_machineGunArmShotStates[self->state](self, weaponData);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            AddUnitHitCapsule(self, weaponData);
            return;
        case 1:
            SpawnAnimatedSpriteAtLinkOffset(self, weaponData, 0);
            RemoveEffectAndUnit(self, weaponData);
            return;
        case 2:
            AddUnitHitCapsule(self, weaponData);
            SpawnMachineGunArmHitBurstAtLinkOffset(self, weaponData, 0);
            RemoveEffectAndUnit(self, weaponData);
            return;
        case 3:
            RemoveEffectAndUnit(self, weaponData);
    }
}
