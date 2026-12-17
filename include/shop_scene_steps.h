#ifndef MML2_SHOP_SCENE_STEPS_H
#define MML2_SHOP_SCENE_STEPS_H

#include "scene_event_steps.h"

extern EventSceneStepFunc g_shopSceneSteps[3];

void RunShopScene(EventScene *scene);
void OpenShopScene(EventScene *scene);
void RunShopSceneUntilClosed(EventScene *scene);
void ShowShopMessageAndEndScene(EventScene *scene);

#endif
