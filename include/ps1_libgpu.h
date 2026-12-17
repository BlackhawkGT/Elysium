#ifndef MML2_PS1_LIBGPU_H
#define MML2_PS1_LIBGPU_H

#include "draw_env.h"
#include "gpu_primitives.h"

int ResetGraph(int mode);
void SetDispMask(int mask);
int DrawSync(int mode);

DRAWENV *SetDefDrawEnv(DRAWENV *environment, int x, int y, int width, int height);
DISPENV *SetDefDispEnv(DISPENV *environment, int x, int y, int width, int height);
DISPENV *PutDispEnv(DISPENV *environment);

int ClearImage(RECT *rect, unsigned char red, unsigned char green, unsigned char blue);
int ClearImage2(RECT *rect, unsigned char red, unsigned char green, unsigned char blue);
int LoadImage(RECT *rect, unsigned long *pixels);
int LoadImage2(RECT *rect, unsigned long *pixels);
int StoreImage2(RECT *rect, unsigned long *pixels);
int MoveImage(RECT *rect, int x, int y);
int MoveImage2(RECT *rect, int x, int y);

unsigned long *ClearOTagR(unsigned long *orderingTable, int length);
void DrawOTagEnv(unsigned long *orderingTable, DRAWENV *environment);
void AddPrim(void *orderingTable, void *primitive);

unsigned short GetTPage(int colorMode, int blendMode, int x, int y);
unsigned short GetClut(int x, int y);
void SetDrawArea(DR_AREA *primitive, RECT *rect);
void SetDrawOffset(DR_OFFSET *primitive, unsigned short *offset);
void SetDrawTPage(DR_TPAGE *primitive, int drawOnDisplay, int dither, int texturePage);
void SetDrawMove(DR_MOVE *primitive, RECT *rect, int x, int y);
void SetDrawMode(DR_MODE *primitive, int drawOnDisplay, int dither, int texturePage, RECT *window);

#endif
