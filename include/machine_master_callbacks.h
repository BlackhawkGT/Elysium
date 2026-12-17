#ifndef MML2_MACHINE_MASTER_CALLBACKS_H
#define MML2_MACHINE_MASTER_CALLBACKS_H
#include "entity.h"
#include "event_scene.h"
#include "state_tables.h"
#include "zimmerman_glyde_gun.h"
extern void (*g_zimmermanSteps[])(Actor *self);
extern void (*g_pokteQuizTrioSteps[2])(Actor *self, PokteQuizTrioData *data);
extern void (*g_flutterNinoArrivalStates[])(Actor *self);
extern void (*g_flutterOpeningPart2Variants[])(Actor *self, EventScene *scene);
extern void (*g_hoverGustaffVariant1States[])(Actor *self, EventScene *scene);
int Zimmerman_TakeDamage(Actor *self);
void Zimmerman_Die(Actor *self);
void PokteQuizTrio_SteerByMode(Actor *self, PokteQuizTrioData *data);
int TurnByteAngleFast(Actor *self, PokteQuizTrioData *data);
int TurnByteAngleSlow(Actor *self, PokteQuizTrioData *data);
#endif
