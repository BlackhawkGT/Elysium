#ifndef MML2_KIMOTOMA_TRUCK_SCENE_H
#define MML2_KIMOTOMA_TRUCK_SCENE_H
#include "entity.h"
#include "event_scene.h"
#include "handler_tables.h"
extern Handler g_kimotomaTruckSteps[7];
void KimotomaTruck_RunState(Model *self);
void TalkToKimotomaTruck(Model *self);
#endif
