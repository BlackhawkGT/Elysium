#ifndef MML2_QUAILBON_H
#define MML2_QUAILBON_H

#include "scalar_types.h"
#include "hit_record.h"

struct Actor;
struct EntityBody;

void Quailbon_AimAtPlayer(struct Actor *self);
uint32_t Quailbon_TakeDamage(struct Actor *self);
void Quailbon_ExplodeAndReleaseBirdbot(struct Actor *self);

extern void (*g_quailbonSteps[])(struct Actor *self);

typedef struct QuailbonData {
    uint8_t *target;
    int16_t stepTimer;
    int16_t cellIndex;
    HitRecord hit;
    uint8_t status;
    uint8_t _11;
    int16_t goalHeading;
    union {
        struct {
            uint8_t action;
            signed char actionPhase;
        } bytes;
        uint16_t actionAndPhase;
    } actionData;
    int16_t actionTimer;
    int16_t aimAngle;
    signed char cellColumn;
    signed char cellRow;
    uint8_t _1C[2];
    uint8_t triedCells;
    signed char burstCounter;
} QuailbonData;

#define QUAILBON_BUSY 0x20

#define QUAILBON_DATA(e) ((QuailbonData *)&(e)->data)

int Quailbon_FindReachableTarget(struct Actor *self, QuailbonData *data);
void Quailbon_AlignToGrid(struct Actor *self);
int Quailbon_AimTowardCell(struct Actor *self, int cellX, int cellZ);
uint32_t Quailbon_RealignIfTargetLost(struct Actor *self, struct EntityBody *target);

#endif
