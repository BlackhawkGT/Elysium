#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "audio_functions.h"

/* 0x800F7B7C */
void CalincaTrain_CalincaTundra_RunStep(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (self->life < 0 && !IsGameFlagSet(FLAG_CALINCA_TRAIN_DESTROYED)) {
        SetGameFlag(FLAG_CALINCA_TRAIN_DESTROYED);
        SetGameFlag(FLAG_WALK_THROUGH_EXITS_OFF);
        self->step = 10;
        PlaySoundPanned(SOUND_CALINCA_TRAIN_DESTROYED, 0, 0);
    }
    if (!(data->flags & 1) && self->life < (int16_t)self->maxLife / 3) {
        PlaySoundPanned(SOUND_CALINCA_TRAIN_LOW_LIFE, 0, 0);
        data->flags |= 1;
    }
    g_calincaTrainCalincaTundraSteps[self->step](self);
    QueueCollisionProbe(self, 1, -1, 0);
}
