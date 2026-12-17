#include "callbacks_entity.h"
#include "character_functions.h"
#include "data_flutter_fire.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E98B8 */
void PlayDataIdleSound(Actor *self)
{
    int sounds[2] = { 0x155, 0x15e };
    uint32_t seed;
    if (g_dataFlutterFireData->idleSoundTimer == 0) {
        seed = NEXT_RANDOM2();
        g_dataFlutterFireData->idleSoundTimer = (seed & 0x1f) + 180;
        PlaySoundAt(sounds[seed >> 5 & 1], &self->position.coordinates);
        return;
    }
    g_dataFlutterFireData->idleSoundTimer--;
}
