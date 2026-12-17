#include "handler_tables.h"
#include "state_tables.h"

struct JoeData;
void Joe_AllowTalkOnlyOnActorCue2(Actor *self, struct JoeData *track, EventScene *scene);

/* 0x80100EF0 */
Handler g_joeUnusedStates[] = {
    Joe_AllowTalkOnlyOnActorCue2,
};
