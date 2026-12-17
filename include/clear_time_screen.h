#ifndef MML2_CLEAR_TIME_SCREEN_H
#define MML2_CLEAR_TIME_SCREEN_H

#include "event_scene.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "menus.h"
#include "main_memory_card.h"
#include "event_scene_render.h"
#include "clear_time_sprite_position.h"

typedef EventSprite ClearTimeSprite;
extern void (*g_stage54Event76Steps[3])(EventScene *scene);
extern SceneWord g_stage54Event76CameraScript[2];
extern EventStep g_stage54Event76Timeline[3];
extern LoadGameMenuStep g_clearDataSaveSteps[7];
extern uint32_t g_clearTime;
extern uint8_t g_stage54Event76Messages[];
extern ClearTimeSprite g_clearTimeSprites[15];
void Stage54Event76_FadeOutAndRestartMainFlow(EventScene *scene);

void Stage54Event76_ShowClearTime(EventScene *scene);

#endif
