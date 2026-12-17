#ifndef MML2_DRILL_BON_STEPS_H
#define MML2_DRILL_BON_STEPS_H

#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* DrillBonData.status bits. */
#define DRILL_BON_SINKING 0x8
/* Set from the end of the arm launch until the arm is back; the body is armored meanwhile. */
#define DRILL_BON_ARM_LAUNCHED 0x10
/* Set when it recovers from a fall above half life; the arm launch step then charges with the drill instead. */
#define DRILL_BON_SKIP_ARM_LAUNCH 0x20

/* DrillBonData.flags bits. */
#define DRILL_BON_FALLING 0x2
#define DRILL_BON_LIFTED 0x4
/* Set while it sinks into the floor; it glows red. */
#define DRILL_BON_BURNING 0x8
#define DRILL_BON_DRILL_SPINNING 0x10
#define DRILL_BON_ALERTED 0x20
/* Set when the lob is chosen and cleared once it faces the player to fire; while set, a far player gets the arm
   attack instead. */
#define DRILL_BON_LOB_CHOSEN 0x80

extern ActorFunc g_drillBonSteps[];
extern CollisionShape g_drillBonBuriedCollisionShape;

#endif
