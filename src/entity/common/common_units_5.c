#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dust_puff_work.h"
#include "energy_blast_glow.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_gun_unit_effects.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "wrapped_weapon_updates.h"
/* 0x8010B8B8 */
void MachineGunArmHitBurst_Init(Unit *self, uint8_t *data)
{
    int i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 0; i < 8; i++) {
        data[i] = i * 8 + (NEXT_RANDOM2() & 7);
        data[8 + i] = NEXT_RANDOM2() & 0xf;
    }
    self->spawn.settings.spawnSetting = 5;
    DrawMachineGunArmHitBurst(self, data);
    self->state++;
}

/* 0x8010ABF0 */
void MachineGunArmBulletGlow_Init(Unit *self, EnergyBlastGlowData *data)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.x = (NEXT_RANDOM2() & 0x1f) - 16;
    self->position.y = (NEXT_RANDOM2() & 0x1f) - 16;
    self->position.z = 0;
    AddMachineGunArmBulletGlowSprite(self, data);
    self->state++;
}
