#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_window.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "vacuum_arm_work.h"
#include "sound_names.h"

/* 0x8010A1FC */
void VacuumArmVortex_Init(Unit *self, ParticleSet *data)
{
    uint32_t i;
    self->spawn.settings.spawnSetting3 = 1;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->spawn.settings.spawnSetting4 = 0x1a;
    for (i = 0; i < 16; i++) {
        data->angle[i] = NEXT_RANDOM2() & 0x3f;
        data->radius[i] = (NEXT_RANDOM2() & 0x7f) + 64;
        data->timeLeft[i] = (NEXT_RANDOM2() & 0xf) + 16;
        data->size[i] = 4;
    }
    DrawVacuumArmVortex(self, data);
    PlaySoundAtPlayer(SOUND_VACUUM_ARM_START);
    self->state++;
}
