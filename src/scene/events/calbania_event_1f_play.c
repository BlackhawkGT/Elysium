#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calbaniaEvent1FSteps[];

/* 0x800FDBB4 */
void PlayCalbaniaEvent1F(EventScene *scene)
{
    g_calbaniaEvent1FSteps[scene->step](scene);
}
