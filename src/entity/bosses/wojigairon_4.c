#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "weapon_functions.h"
#include "wojigairon.h"
#include "world_functions.h"
#include "wojigairon_movement.h"


/* 0x800EBE98 */
void Wojigairon_ChooseNextAction(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;
    signed char i;
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) != 0 || self->statsRow == 2) {
        if ((int)GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 2560) {
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                if ((char)Wojigairon_GetTurnStartFrame(self) == 0) {
                    self->animation = 23;
                    data->animationStartFrame = 0;
                    self->step = 7;
                    self->phase = 0;
                    self->subPhase = 0;
                    self->pitchSpeed = 22;
                    PlaySoundAt(SOUND_WOJIGAIRON_CLOSE_RANGE_ATTACK_START, &self->position.coordinates);
                    return;
                }
                self->animation = 21;
                data->animationStartFrame = 0;
                self->step = 7;
                self->phase = 0;
                self->subPhase = 0;
                self->pitchSpeed = 22;
                PlaySoundAt(SOUND_WOJIGAIRON_CLOSE_RANGE_ATTACK_START, &self->position.coordinates);
                return;
            }
        }
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) != 0) {
            self->animation = 25;
            data->animationStartFrame = 0;
            self->step = 6;
            self->phase = 0;
            self->subPhase = 0;
            return;
        }
        self->animation = 17;
        data->animationStartFrame = 0;
        self->step = 8;
        self->phase = 0;
        self->subPhase = 0;
        return;
    }
    NEXT_RANDOM2();
    switch (g_randomSeed & 3) {
        default:
            data->shotCount = 0;
            for (i = 0; i < 32; i++) {
                if (*(signed char *)&g_objects[i].flags != 0 && g_objects[i].type == 0x1a) {
                    data->shotCount++;
                }
            }
            if ((signed char)data->debrisRounds > 2 || (NEXT_RANDOM2() & 3) == 0) {
                if ((signed char)data->shotCount < 8) {
                    data->debrisRounds = 0;
                    self->step = 3;
                    self->phase = 0;
                    self->subPhase = 0;
                    return;
                }
            }
            self->animation = 38;
            data->animationStartFrame = 0;
            self->step = 1;
            self->phase = 0;
            self->subPhase = 0;
            data->debrisRounds++;
            return;
        case 0:
            self->animation = 36;
            data->animationStartFrame = 0;
            self->step = 4;
            self->phase = 0;
            self->subPhase = 0;
            break;
    }
}
