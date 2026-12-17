#include "entity_helpers.h"
#include "state_tables.h"
#include "townsperson.h"
#include "collision_shape.h"

struct JoeData;
void Joe_Init(Actor *self, struct JoeData *track);
void Joe_RunStep(Actor *self, struct JoeData *track);
void Joe_WaitForExamine(Actor *self, struct JoeData *track);
void Joe_TalkToPlayer(Actor *self, struct JoeData *track);

/* 0x80100EDC in DAT/ST0FT.BIN */
void (*g_joeSteps[])(Actor *self, struct JoeData *track) = {
    Joe_WaitForExamine,
    Joe_TalkToPlayer,
};

/* 0x80100ED0 */
Handler g_joeStates[] = {
    Joe_Init,
    Joe_RunStep,
    RemoveActorState,
};

/* 0x80100EC4 */
CollisionCylinder g_joeExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};
