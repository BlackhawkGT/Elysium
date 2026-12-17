#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "entity_allocators.h"
#include "wrapped_weapon_updates.h"

/* 0x8010A808 */
void ReflectorArmShot_SpawnCommonUnit(Effect *self, PlayerWeaponData *data)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = 0;
        unit->spawnFlags |= 5;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = data->level * 8 + 128;
        unit->spawn.settings.spawnSetting3 = 1;
    }
}

/* 0x8010A898 */
void AddGraySprite(Effect *self, PlayerWeaponData *data)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = 0xf0808080;
    packet[3] = 0x22000000;
    packet[2] = (uint16_t)self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units
                                                                        << 16;
    packet[4] = 0x20000 | (uint16_t)self->position.components.z.parts.units;
    packet[5] = (data->level * 8 + 0x10) * 0x10000u;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}
