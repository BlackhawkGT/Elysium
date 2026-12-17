#include "single_hit_damage.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "tanks.h"
#include "sound_names.h"

/* 0x800EF03C */
int TakeHitDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int hitResult;
    hitResult = 0;
    hit = BONNE_TANK_DATA(self)->hitData.hit;
    damage = hit & HIT_DAMAGE;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            hitResult = 1;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}
