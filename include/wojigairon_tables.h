#ifndef MML2_WOJIGAIRON_TABLES_H
#define MML2_WOJIGAIRON_TABLES_H

#include "cell_area.h"
#include "collision_shape.h"
#include "scalar_types.h"

extern CellArea g_wojigaironPlayerAreas[9];
extern CellArea g_wojigaironWindowAreas[2];
extern int16_t g_wojigaironWindowTurnByFrame[48];
extern int16_t g_wojigaironShardSpread[32]; /* x, y pairs */
extern CollisionShape g_wojigaironVariant2CollisionShape;
struct Actor;
void Wojigairon_SpawnModelsAtMapPiece(struct Actor *self);
#define WOJIGAIRON_SMASHED_WINDOW_A 0x8
#define WOJIGAIRON_SMASHED_WINDOW_B 0x10

extern uint8_t g_wojigaironFightStatsRows[];
extern void (*g_wojigaironSteps[])(struct Actor *);
void Wojigairon_SetPositionAndSpawnFlameTrail(struct Actor *self, short *point);

#endif
