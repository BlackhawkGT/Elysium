#include "frame_counter.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gemeinschaft_janfoden.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "audio_functions.h"
void Gemeinschaft_CalincaTundra_SpawnServbot();


/* 0x800EF610 */
void Gemeinschaft_CalincaTundra_DriveAndSpawnServbots(Actor *self)
{
    signed char i;
    signed char activeCount;
    GemeinschaftData *data = GEMEINSCHAFT_DATA(self);
    activeCount = 0;
    if ((g_frameCounter & 0x3f) == 0) {
        for (i = 0; i < 16; i++) {
            if ((g_actorLiveMask >> 16 & 1 << i) != 0) {
                activeCount++;
            }
        }
        if (activeCount < 3) {
            Gemeinschaft_CalincaTundra_SpawnServbot(self, 1);
            if (((NEXT_RANDOM2()) & 3) == 0) {
                PlaySoundPanned(0x27b, 0, 0);
            }
        }
    }
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (data->frameCount == 75) {
        data->frameCount = 0;
        PlaySoundPanned(SOUND_GEMEINSCHAFT_ENGINE, 0, 0);
        return;
    }
    data->frameCount++;
}
