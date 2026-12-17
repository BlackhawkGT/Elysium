#include "audio_listener.h"
#include "game_globals.h"
#include "game_functions.h"

/* 0x80020488 */
int PlaySoundAtPlayer(int argument)
{
    EntityBody *player = &g_playerEntity;
    const EntityPosition *source = &player->position.components;
    if (((uintptr_t)source & 0x1FFFFF) == ((uintptr_t)g_audioListenerPos & 0x1FFFFF))
        return PlaySoundAt(argument, 0);
    return PlaySoundAt(argument, source);
}
