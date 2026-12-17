#ifndef MML2_WAVE_FIGHT_CONTROLLER_H
#define MML2_WAVE_FIGHT_CONTROLLER_H

#include "entity.h"

typedef struct WaveFightControllerData {
    Actor *hoverGustaff;
    Actor *drillBon;
    Model *target;
    int16_t voiceTimer;
    uint8_t voiceFlags;
    uint8_t _0F;
} WaveFightControllerData;

typedef union WaveFightController {
    SmallEntity entity;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        WaveFightControllerData data;
    } fight;
} WaveFightController;

#define WAVE_FIGHT_DATA(e) (&((WaveFightController *)(e))->fight.data)

/* voiceFlags: the line for a player who stops attacking played once, so next time the other line plays. */
#define WAVE_FIGHT_IDLE_LINE_PLAYED 0x01

#endif
