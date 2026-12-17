#ifndef MML2_BOSS_SCENE_VARIANTS_H
#define MML2_BOSS_SCENE_VARIANTS_H

#include "event_scene.h"

struct Actor;
extern void (*g_drillBonVariant2SceneMoves[])(struct Actor *self, EventScene *scene);
extern void (*g_hoverGustaffVariant1SceneVariants[])(struct Actor *self, EventScene *scene);

#endif
