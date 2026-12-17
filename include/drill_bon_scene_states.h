#ifndef MML2_DRILL_BON_SCENE_STATES_H
#define MML2_DRILL_BON_SCENE_STATES_H

#include "entity.h"
#include "event_scene.h"
#include "drill_bon.h"
#include "struct_copies.h"

extern void (*g_drillBonVariant1States[])(Actor *self, EventScene *scene);
extern void (*g_drillBonVariant2States[])(Actor *self, EventScene *scene);

#endif
