#include "boss_functions.h"
#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "weapon_records.h"

/* 0x8010A8B4 */
void DestroyUnitEffect(struct Effect *self, struct PlayerWeaponData *unusedState)
{
    RemoveEffect(self);
}

/* 0x800CBC34 */
uint32_t IsFireButtonHeldForWeapon(Player *player)
{
    uint16_t buttonsHeld = player->buttonsHeld;
    if (((buttonsHeld & player->specialWeaponButton) != 0 && player->currentSpecialWeapon != 0 &&
         player->specialWeaponEnergy >= player->specialWeaponShotCost &&
         g_weaponRecords[player->currentSpecialWeapon].firesWhileMoving == 0) ||
        ((buttonsHeld & player->mainWeaponButton) != 0 &&
         g_weaponRecords[player->currentMainWeapon].firesWhileMoving == 0)) {
        return 1;
    }
    return 0;
}

/* 0x800CD78C */
uint32_t Rimblemenji_CheckFellBelowHeight(Player *self, int height)
{
    if (((self->position.components.y.parts.units < GetEntityFloorHeight((EntityBody *)self))
             ? self->position.components.y.parts.units
             : GetEntityFloorHeight((EntityBody *)self)) > height &&
        (((signed char)self->airborne == 0 || (signed char)self->wasAirborne == 0) && g_eventSceneFlags == 0)) {
        self->status |= PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR;
        self->statusTimers[0] = 512;
        return 1;
    }
    return 0;
}
