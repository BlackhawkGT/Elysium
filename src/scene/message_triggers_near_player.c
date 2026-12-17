#include "audio_listener.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_triggers_near_player.h"
#include "scene_message_triggers.h"

#define VECTOR_DECL          \
    EntityPosition position; \
    int radius
#define VECTOR_FILL(p)                                           \
    radius = *(signed char *)&(p)->spawn.settings.spawnSetting4; \
    position.x.value = (int)(p)->position.x * 65536;             \
    position.y.value = (int)(p)->position.y * 65536;             \
    position.z.value = (int)(p)->position.z * 65536

/* 0x800ED418 */
void TutorialHints_StartDialogueIfPlayerNearXZ(SmallEntity *self)
{
    VECTOR_DECL;
    if (!self->step) {
        self->step = 1;
        return;
    }
    VECTOR_FILL(self);
    if (GetDistanceXZ(g_playerPos, &position) <= radius * 256)
        StartDialogueAndSetFlag(self);
    else
        RemoveSmallEntity(self);
}

/* 0x800ED4B8 */
void TutorialHints_StartDialogueIfPlayerNear3D(SmallEntity *self)
{
    VECTOR_DECL;
    VECTOR_FILL(self);
    if (GetDistance3D(g_playerPos, &position) <= radius * 256)
        StartDialogueAndSetFlag(self);
    else
        RemoveSmallEntity(self);
}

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
