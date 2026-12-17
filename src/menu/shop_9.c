#include "shop_scene_steps.h"

/* 0x800EBAA0 */
void RunShopScene(EventScene *scene)
{
    g_shopSceneSteps[scene->step](scene);
}

/* 0x800F1690 */
EventSceneStepFunc g_shopSceneSteps[3] = { OpenShopScene, RunShopSceneUntilClosed, ShowShopMessageAndEndScene };
