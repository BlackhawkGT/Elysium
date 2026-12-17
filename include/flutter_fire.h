#ifndef MML2_FLUTTER_FIRE_H
#define MML2_FLUTTER_FIRE_H

#include "scalar_types.h"

typedef struct {
    uint8_t u;
    uint8_t v;
    uint8_t w;
    uint8_t h;
    uint8_t dur;
    uint8_t next;
    uint8_t pad[2];
} FlutterFireAnimationFrame;

typedef struct {
    uint16_t tpage;
    uint16_t clut;
    uint32_t strength;
} FlutterFireTexturePage;

extern FlutterFireAnimationFrame g_flutterFireFrames[4][16];
extern FlutterFireTexturePage g_flutterFireTexturePages[4];

typedef struct FlutterFireState {
    int32_t flicker;
    uint8_t firesBurning;
    uint8_t firesPutOut;
    uint16_t extraFireTrigger;
    uint16_t dataFlags;
    uint16_t deckTimer;
    uint16_t livingRoomTimer;
    uint16_t kitchenTimer;
    uint16_t idleTimer;
} FlutterFireState;
extern FlutterFireState *g_dataFireStatus;

int TickTimerUntilDialogueEnds(uint16_t *counter, unsigned limit);

struct StageEventState;

int ShowFlutterFireMessage(uint16_t message);
int CheckFlutterIdleTimeout(struct StageEventState *state);

#endif
