#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_doorScene1Steps[];

/* 0x800EF328 */
void RunDoorScene1(EventScene *scene)
{
    g_doorScene1Steps[scene->step](scene);
}

extern EventSceneStepFunc g_doorScene2Steps[];

/* 0x800FA840 */
void RunDoorScene2(EventScene *scene)
{
    g_doorScene2Steps[scene->step](scene);
}

extern EventSceneStepFunc g_doorScene6Steps[];

/* 0x800FB15C */
void RunDoorScene6(EventScene *scene)
{
    g_doorScene6Steps[scene->step](scene);
}

extern EventSceneStepFunc g_eventScene8Steps[];

/* 0x800EFE58 */
void RunEventScene8(EventScene *scene)
{
    g_eventScene8Steps[scene->step](scene);
}
