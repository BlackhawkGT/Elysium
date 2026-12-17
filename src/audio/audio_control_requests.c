#include "audio_functions.h"
#include "audio_listener.h"
#include "audio_looping_sounds.h"
#include "game_globals.h"

/* 0x8002091C */
int QueueAudioCommand5(void)
{
    AudioCommand *record = AllocateAudioCommand(5);

    if (record == 0) {
        return -1;
    }
    return 0;
}

/* 0x80020A50 */
int QueueAudioCommand3(int argument, int first, int second)
{
    AudioCommand *command = AllocateAudioCommand(3);
    if (!command)
        return -1;
    command->argument = (uint16_t)argument;
    command->volumeOffset.words.lo = 0;
    command->volumeOffset.words.hi = 0;
    command->pair8.words.lo = (uint16_t)first;
    command->pair8.words.hi = (uint16_t)second;
    return 0;
}

/* 0x800206DC */
int StartLoopingSoundAtPlayer(unsigned control, int value)
{
    EntityBody *player = &g_playerEntity;
    const EntityPosition *position = &player->position.components;
    /* Compares the addresses without their memory segment bits. */
    if (((uintptr_t)position & 0x1FFFFF) == ((uintptr_t)g_audioListenerPos & 0x1FFFFF))
        return StartLoopingSoundAt(control, 0, value);
    return StartLoopingSoundAt(control, position, value);
}

/* 0x80020844 */
int MoveLoopingSoundToPlayer(unsigned control, int value)
{
    EntityBody *player = &g_playerEntity;
    const EntityPosition *position = &player->position.components;
    /* Compares the addresses without their memory segment bits. */
    if (((uintptr_t)position & 0x1FFFFF) == ((uintptr_t)g_audioListenerPos & 0x1FFFFF))
        return MoveLoopingSound(control, 0, value);
    return MoveLoopingSound(control, position, value);
}
