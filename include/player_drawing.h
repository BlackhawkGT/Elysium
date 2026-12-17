#ifndef MML2_PLAYER_DRAWING_H
#define MML2_PLAYER_DRAWING_H

#include "player_struct.h"

extern uint8_t *g_playerMeshes[21];

unsigned int SetupPlayerRenderTransform(Player *player);
void DrawPlayerModel(Player *player);
void EmitPlayerModelGeometry(uint32_t *mesh, uint8_t *modelData, uint32_t *textures);
void DrawPlayer(void);

#endif
