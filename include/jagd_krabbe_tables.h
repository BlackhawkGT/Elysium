#ifndef MML2_JAGD_KRABBE_TABLES_H
#define MML2_JAGD_KRABBE_TABLES_H

#include "callbacks_entity.h"
#include "state_tables.h"
#include "struct_copies.h"

struct Actor;
void JagdKrabbe_Init(struct Actor *self);

typedef union JagdKrabbeMessageLine {
    int32_t value;
    struct {
        int16_t text;
        int16_t high;
    } halves;
} JagdKrabbeMessageLine;

extern JagdKrabbeMessageLine g_jagdKrabbeLine1;
extern JagdKrabbeMessageLine g_jagdKrabbeLine2;
extern JagdKrabbeMessageLine g_jagdKrabbeLine3;
extern ActorFunc g_jagdKrabbeBattleSteps[];

extern JagdKrabbeMessageLine g_jagdKrabbeLines[8];
void JagdKrabbe_SayRandomLine(struct Actor *self);

#endif
