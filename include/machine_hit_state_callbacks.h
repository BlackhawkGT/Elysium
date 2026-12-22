#ifndef MML2_MACHINE_HIT_STATE_CALLBACKS_H
#define MML2_MACHINE_HIT_STATE_CALLBACKS_H
#include "entity.h"
#include "state_tables.h"
#include "entity_stats.h"
#include "struct_copies.h"
#include "machines_small.h"
#include "game_macros.h"
extern ActorFunc g_glydeTankGlydesBaseStates[];
extern ActorFunc g_flutterFlyingShipDockVariant1Steps[];
void Flutter_FlyingShipDock_Variant1_TiltAndSink(Actor *self);
void SpawnMessageTriggerVariant0(uint16_t setting);
#endif
