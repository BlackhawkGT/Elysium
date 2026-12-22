#include "audio_listener.h"
#include "entity.h"
#include "entity_allocators.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "scene_message_triggers.h"
#include "scene_resource_allocators.h"

/* 0x800F1080 */
void SpawnExplosionAtShortPosition(short *position)
{
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->spawnFlags |= 2;
        explosion->type = 7;
        explosion->subtype = 0;
        explosion->variant = 0;
        explosion->position.components.x.value = (int)position[0] * 65536;
        explosion->position.components.y.value = (int)position[1] * 65536;
        explosion->position.components.z.value = (int)position[2] * 65536;
        explosion->spawn.values.spawnValue = position[3];
        explosion->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800FAFFC */
void ShowMessageWhenFlagsMatch(SmallEntity *trigger)
{
    int mustBeSet = (signed char)trigger->spawn.settings.spawnSetting4;
    unsigned matchCount = 0;
    short *flag = (short *)&trigger->position;
    unsigned count = 2;
    do {
        if (*flag != -1) {
            if (mustBeSet & 1)
                matchCount += IsGameFlagSet(*flag);
            else
                matchCount += (unsigned)IsGameFlagSet(*flag) ^ 1u;
        } else
            ++matchCount;
        ++flag;
        mustBeSet >>= 1;
    } while (count-- > 0);
    if (matchCount == 3)
        ShowMessageAndSetFlag(trigger);
}
