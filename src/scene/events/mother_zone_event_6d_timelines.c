#include "event_timeline.h"
#include "game_functions.h"
#include "mother_zone_scene_steps.h"

/* 0x80101934 */
EventStep g_motherZoneEvent6DTimeline[] = { EVENT_STEP(0, 0, 600, MotherZoneEvent6D_SpawnSeraAndExplosions),
                                            EVENT_STEP(0, 1, 1740, MotherZoneEvent6D_WalkPlayerInAndPose),
                                            EVENT_STEP(0, 2, 560, MotherZoneEvent6D_HideSera),
                                            EVENT_STEP(0, 3, 130, MotherZoneEvent6D_ShowSera),
                                            EVENT_STEP(0, 4, 1060, MotherZoneEvent6D_PlacePlayerAndYuna),
                                            EVENT_STEP(0, 5, 850, MotherZoneEvent6D_MoveYunaBody),
                                            EVENT_STEP(0, 6, 530, MotherZoneEvent6D_HidePlayer),
                                            EVENT_STEP(0, 7, 330, MotherZoneEvent6D_ShowPlayerAndPlaceYuna),
                                            EVENT_STEP(0, 8, EVENT_UNTIL_TOLD,
                                                       MotherZoneEvent6D_PlayerTalksAndFadeToWhite),
                                            EVENT_END };
