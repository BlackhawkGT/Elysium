#ifndef MML2_ENTITY_POOL_UPDATES_H
#define MML2_ENTITY_POOL_UPDATES_H

#include "state_tables.h"

typedef int (*StageObjectFunc)(SceneObject *self);
typedef int (*StageModelFunc)(Model *self);
typedef int (*StageUnitFunc)(Unit *self);

extern EffectFunc g_effectTypes[];
extern ModelFunc g_commonModelTypes[];
extern UnitFunc g_commonUnitTypes[];

#define g_currentActor (*(Actor **)FAST_MEMORY_POINTER(0x1F800054))
#define g_currentEffect (*(Effect **)FAST_MEMORY_POINTER(0x1F800058))
#define g_currentObject (*(SceneObject **)FAST_MEMORY_POINTER(0x1F80005C))
#define g_currentModel (*(Model **)FAST_MEMORY_POINTER(0x1F800060))
#define g_currentUnit (*(Unit **)FAST_MEMORY_POINTER(0x1F800064))
#define g_currentSmallEntity (*(SmallEntity **)FAST_MEMORY_POINTER(0x1F800068))

void UpdateMenuActors(void);

#endif
