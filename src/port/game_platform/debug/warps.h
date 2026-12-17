#pragma once
/* The game's side of the warp menu (F2) */

#ifdef __cplusplus
extern "C" {
#endif

struct AreaDoor;
struct AreaDoorSpot;

/* Whether MegaMan is in play where the game would let the sub-screen open, and a warp from there (WarpToArea) */
int CanWarp(void);
/* Where MegaMan arrives in an area, and the door there, or null when he comes from its spawn list. False when the
   area has no spawn list. */
int AreaArrival(int stage, int area, struct AreaDoorSpot *spot, const struct AreaDoor **door);
void WarpTo(int stage, int area, int x, int y, int z, int angle);
/* Whether the game can enter an area, and a warp there through a door into it, else to its spawn list's
   entrance */
int AreaEntrance(int stage, int area);
void WarpToEntrance(int stage, int area);
/* A warp to where MegaMan came into an area */
void WarpToSpot(int stage, int area, int x, int y, int z, int angle);
/* Once a frame, before the game's tasks. After a door of kind 8 it asks for the door's scene once the area is
   in play. */
void ContinueDoorArrival(void);

#ifdef __cplusplus
}
#endif
