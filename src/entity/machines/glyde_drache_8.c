#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"

/* 0x800F2C7C */
int GlydeDracheAce_TakeDamage(Model *self)
{
    unsigned bits;
    unsigned amount;
    int result = 0;
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        return 0;
    }
    bits = GLYDE_DRACHE_DATA(self)->hit.flags;
    amount = bits & HIT_DAMAGE;
    if (amount != 0 && (bits & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((bits & HIT_HEAVY) != 0 || (int)amount >= (int16_t)self->maxLife >> 4) {
            result = 1;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            self->spawn.settings.spawnSetting4 = 15;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -(int)amount) != 0) {
            result = 2;
        }
    }
    return result;
}

/* 0x800F210C */
void GlydeDracheAce_DropBombBurstNearPlayer(Model *self, GlydeDracheData *state)
{
    EntityPosition target;
    int distance;
    int angle;
    target = g_player.position.coordinates;
    distance = GetDistanceXZ(&self->position.coordinates, &target);
    angle = GetHeadingTo(&target, &self->position.coordinates);
    angle = ShortestAngleDelta12(self->rotation.heading, angle);
    if (state->fireTimer == 0) {
        if (self->moveHeading == 0 && (unsigned)(angle + 640) < 1280 && distance <= 1800) {
            state->fireTimer = 16;
            return;
        }
    } else {
        if ((state->fireTimer & 3) == 0) {
            GlydeDrache_SpawnGlydeBomb(self, self->velocity.z >> 2);
        }
        state->fireTimer--;
        if (state->fireTimer == 0) {
            self->moveHeading = 240;
            state->moveFlags &= ~8;
        }
    }
}
