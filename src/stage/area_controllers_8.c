#include "entity.h"
#include "game_functions.h"
#include "spawner_initializers.h"

/* 0x800FF8B4 */
void ResetSpawnerAndStart(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data.words[0], &spawner->data.words[1]);
    ENTITY_START_STATE(spawner, 1);
}
