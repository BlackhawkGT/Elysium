#include "audio_listener.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_triggers_near_player.h"
#include "scene_message_triggers.h"

/* 0x800F61EC */
void ShowMessageWhenPlayerNearXZ(SmallEntity *trigger)
{
    VECTOR_DECL;
    if (!trigger->step) {
        trigger->step = 1;
        return;
    }
    VECTOR_FILL(trigger);
    if (GetDistanceXZ(g_playerPos, &position) <= radius * 256)
        ShowMessageAndSetFlag(trigger);
    else if (trigger->variant == 1)
        RemoveSmallEntity(trigger);
}

/* 0x800F629C */
void ShowMessageWhenPlayerNear3D(SmallEntity *trigger)
{
    VECTOR_DECL;
    VECTOR_FILL(trigger);
    if (GetDistance3D(g_playerPos, &position) <= radius * 256)
        ShowMessageAndSetFlag(trigger);
    else if (trigger->variant == 2)
        RemoveSmallEntity(trigger);
}
