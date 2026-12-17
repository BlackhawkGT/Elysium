#ifndef MML2_STAGE27_ACTOR_MOTION_H
#define MML2_STAGE27_ACTOR_MOTION_H

#include "entity.h"
#include "event_scene.h"

typedef struct BarrellSaulKadaRuinsBData {
    uint32_t timer;
    uint8_t unused[28];
} BarrellSaulKadaRuinsBData;

void Barrell_SaulKadaRuinsB_UpdateMotion(Actor *self, EventScene *scene);
void Barrell_SaulKadaRuinsB_UpdateMovement(Actor *self, EventScene *scene);
void Barrell_SaulKadaRuinsB_UpdateEntrance(Actor *self, EventScene *scene);

#endif
