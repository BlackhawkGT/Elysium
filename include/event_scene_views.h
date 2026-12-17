#ifndef MML2_EVENT_SCENE_VIEWS_H
#define MML2_EVENT_SCENE_VIEWS_H

#include "event_scene.h"

typedef union EventSceneWords {
    EventScene object;
    struct {
        uint8_t _00[4];
        uint32_t word;
    } state;
    struct {
        uint8_t _00[6];
        uint16_t halfword;
    } cues;
} EventSceneWords;

#define EVENT_SCENE_DATA(scene) ((EventSceneWords *)(scene))

#include "game_globals.h"

#define g_eventSceneStep ((signed char)g_eventScene.actorTimeData.actor.actorCue)

#endif
