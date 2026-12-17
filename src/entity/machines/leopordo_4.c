#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "machine_functions.h"
#include "entity_allocators.h"

/* 0x800EF1E4 */
SceneObject *Leopordo_LobShotAtPlayer(Actor *self, int mode)
{
    EntityPosition pos;
    LongVector muzzle;
    EntityRotation ang;
    SceneObject *shot;
    Unit *launchEffect;
    int aimBits;
    uint32_t seed;
    ang.pitch = self->rotation.pitch;
    ang.heading = self->rotation.heading + self->moveHeading;
    ang.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&ang, 0, -4096, -3584);
    pos = g_player.position.coordinates;
    pos.y.parts.units -= 90;
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 7;
        shot->variant = 0;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value + muzzle.y;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        shot->rotation.pitch = 0;
        shot->rotation.heading = self->rotation.heading + self->moveHeading;
        shot->rotation.roll = 0;
        if (mode == 0) {
            aimBits = IsOffScreenAndFar(&self->position.coordinates, 0) ? 0 : 0x1552900;
            seed = NEXT_RANDOM2();
            if ((int32_t)((uint32_t)aimBits << (seed & 0x1f)) >= 0) {
                seed = NEXT_RANDOM2();
                pos.x.parts.units += ((int)(seed & 0xf) - 8) * 128;
                seed = NEXT_RANDOM2();
                pos.z.parts.units += ((int)(seed & 0xf) - 8) * 128;
            }
            shot->velocity.x = 0;
            shot->velocity.y = CalcArcSpeedY(&shot->position.coordinates, &pos, 1536, 48, 6000);
            shot->velocity.z = -1536;
        } else {
            shot->velocity.x = 0;
            shot->velocity.y = -256;
            shot->velocity.z = -1024;
        }
        shot->acceleration.y = 48;
        shot->moveHeading = 32;
        shot->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
        shot->spawn.values.spawnValue2 = 0xad;
        launchEffect = CreateCommonUnit();
        if (launchEffect != 0) {
            launchEffect->flags = 3;
            launchEffect->type = 0;
            launchEffect->variant = 3;
            launchEffect->spawnFlags |= 2;
            launchEffect->position.x = shot->position.components.x.parts.units;
            launchEffect->position.y = shot->position.components.y.parts.units;
            launchEffect->position.z = shot->position.components.z.parts.units;
            launchEffect->spawn.values.spawnValue = 192;
        }
    }
    return shot;
}
