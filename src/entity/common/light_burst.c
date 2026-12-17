#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_gun_unit_effects.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "wrapped_weapon_updates.h"

/* 0x8010B974 */
void MachineGunArmHitBurst_DrawUntilExpired(Unit *unit, uint8_t *data)
{
    if (--*(signed char *)&unit->spawn.settings.spawnSetting) {
        DrawMachineGunArmHitBurst(unit, data);
        return;
    }
    RemoveUnit(unit);
}
