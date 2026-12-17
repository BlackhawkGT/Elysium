#ifndef MML2_GAMEPLAY_RENDER_LIST_H
#define MML2_GAMEPLAY_RENDER_LIST_H

#include "game_task_loop.h"
#include "main_game_loop.h"
#include "player_drawing.h"

void SwitchToFastMemoryStack(void);
void RestoreStack(void);
void DrawMissionBanner(void);
void DrawHud(void);
void DrawLockOnReticle(void);
void DrawAutoNavArrow(void);
void DrawPulsingShapes(void);
void DrawShadows(void);
void DrawBackgroundLayers(void);
void DrawBackgroundGradient(void);
void DrawEntities(void);

#endif
