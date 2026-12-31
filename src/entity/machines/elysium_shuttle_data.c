#include "state_tables.h"

void ElysiumShuttle_Bob(Actor *self);
void ElysiumShuttle_BobUntilTold(Actor *self);
void ElysiumShuttle_StayTiltedUp(Actor *self);

/* 0x80103874 in DAT/ST1F01T.BIN */
ActorFunc g_elysiumShuttleKinds[] = {
    ElysiumShuttle_Bob,
    ElysiumShuttle_BobUntilTold,
    ElysiumShuttle_StayTiltedUp,
};
