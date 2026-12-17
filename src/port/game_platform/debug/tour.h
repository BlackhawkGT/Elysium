#pragma once
/* The tour that warps through every area, so two builds' traces can be compared, and the story tour that shows
   every area in each of its story states */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void TourStart(int slot, int frames, int first);
void StoryTourStart(int frames, int first);
int TourLoadSave(void);
void TourStep(void);
uint16_t TourButtons(void);
int TourActive(void);

#ifdef __cplusplus
}
#endif
