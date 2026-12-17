#ifndef MML2_KLAYMOOR_POKTE_STATES_H
#define MML2_KLAYMOOR_POKTE_STATES_H
#include "entity.h"
#include "klaymoor.h"
extern void (*g_klaymoorPokteStates[])(Actor *self);
void Klaymoor_Pokte_Init(Actor *self);
#endif
