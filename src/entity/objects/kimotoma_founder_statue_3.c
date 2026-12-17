#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F79F0 */
int KimotomaFounderStatue_ApplyDamage(Model *self)
{
    unsigned hit = g_founderStatueData->hit.flags, damage = hit & HIT_DAMAGE;
    if ((hit & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) && damage) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (!(g_founderStatueData->flags & 2) && AddEntityLife(self, -damage)) {
            return -1;
        }
        return 1;
    }
    return 0;
}
