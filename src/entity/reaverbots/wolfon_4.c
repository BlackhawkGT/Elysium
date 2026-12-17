#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "life_and_energy.h"
#include "main_tables.h"
#include "wolfon.h"
#include "wolfon_states.h"
#include "sound_names.h"

/* 0x800EC78C */
int Wolfon_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    WolfonData *data = WOLFON_DATA(self);
    hit = data->hit.flags;
    if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        if (AddEntityLife(self, -damage) != 0) {
            if ((data->status & WOLFON_DEFEATED) == 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                data->status |= WOLFON_DEFEATED;
                return -1;
            }
        } else if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            data->savedHeading = data->hitHeading;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            return 0;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    if ((data->status & WOLFON_TAKES_HITS) != 0 && (hit & HIT_STRENGTH_RESULT) != 0 && (hit & 0x4000000) != 0) {
        if (AddEntityLife(self, -(hit & HIT_DAMAGE)) != 0) {
            if ((data->status & 4) == 0) {
                if ((data->status & WOLFON_DEFEATED) == 0) {
                    self->step = 8;
                    ENTITY_RESET_PHASE(self);
                    data->status |= WOLFON_DEFEATED;
                }
            }
            return 0;
        }
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    return 0;
}
