#ifndef MML2_GAMEPLAY_ACTIVE_H
#define MML2_GAMEPLAY_ACTIVE_H
#include "gameplay_state.h"
#include "gameplay_transition_calls.h"
#include "screen_fade_state.h"
#include "event_scene_views.h"
#include "spawner_operations.h"
#include "entity_pool_control.h"
#include "map_streams.h"
#include "main_disc_file_requests.h"
#include "main_disc_queue_maintenance.h"
#include "main_calls.h"
#include "scene_spawn_state.h"
#define POOLS_BACKGROUND_LAYERS 0x1000
void UpdateDialogue(void);
void UpdateStageEvents(void);
void RestartSpawners(void);
extern uint32_t g_subScreenFileSectorOffset;
void GameplayStateActive(GameplayState *gameplay);
#endif
