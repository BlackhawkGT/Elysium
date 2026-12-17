#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_misc.h"
#include "player_struct.h"
#include "race_state.h"
#include "stage_shared_values.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

/* 0x800E74F4 */
void RaceHourglass_FloatUntilTouched(Model *self)
{
    RaceHourglassData *data = RACE_HOURGLASS_DATA(self);
    EntityPosition *position;
    EntityPosition playerChest;
    Player *player;

    self->rotation.heading = self->rotation.heading + 0x20 & ANGLE_MASK;
    self->position.components.y.value = data->baseY + rcossin_tbl[(data->size * 32 & ANGLE_MASK) * 2] * 256;
    data->size++;
    position = &self->position.coordinates;
    player = &g_player;
    playerChest.x.value = player->position.components.x.value;
    playerChest.y.value = player->position.components.y.value - 0x800000;
    playerChest.z.value = player->position.components.z.value;
    if ((uint32_t)GetDistance3D(&playerChest, position) < 176) {
        SetSecondaryMotionModeBits(self, 1, 1);
        self->tint = ENTITY_TINT_HALF;
        *position = player->position.coordinates;
        self->position.components.y.parts.units -= 128;
        g_stageSharedValues.race.freezeFrames = 60;
        PlaySoundAt(SOUND_RACE_HOURGLASS_PICKUP, position);
        data->size = 16;
        ENTITY_START_STATE(self, 2);
    }
}
