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
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "menu_data.h"
#include "player_data.h"
#include "player_views.h"
#include "wrapped_weapon_updates.h"

/* 0x8010A638 */
void AddUnitHitCapsule(Effect *self, PlayerWeaponData *data)
{
    ShortVector capsuleStart;
    ShortVector capsuleEnd;

    capsuleStart.x = self->position.components.x.parts.units + data->work.link->position.x;
    capsuleStart.y = self->position.components.y.parts.units + data->work.link->position.y;
    capsuleStart.z = self->position.components.z.parts.units + data->work.link->position.z;
    capsuleEnd.x = self->previousPosition.x.parts.units + data->work.link->position.x;
    capsuleEnd.y = self->previousPosition.y.parts.units + data->work.link->position.y;
    capsuleEnd.z = self->previousPosition.z.parts.units + data->work.link->position.z;
    AddHitCapsule(&capsuleStart.x, 8, &capsuleEnd.x, 8, &self->hit,
                  (uint32_t)self->index << 24 | HIT_RECORD_CONTACT_POINT | 0x201000, data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A234 */
void ShiningLaserEffect_FadeOut(Effect *self, BladeArmBeamData *data)
{
    if (data->age != 0) {
        UpdatePlayerWeaponHitCapsule(self, data);
        return;
    }
    RemoveEffect(self);
}
