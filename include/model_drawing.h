#ifndef MML2_MODEL_DRAWING_H
#define MML2_MODEL_DRAWING_H

#include "entity.h"
#include "model_animation.h"
#include "main_draw_commands.h"

#define g_menuActors (&g_actors[24])
void DrawActorModel(Actor *actor, uint8_t *modelData);
void DrawSimpleModel(Model *entity, uint8_t *modelData);
void DrawMenuActors(void);
#include "game_globals.h"

#endif
