#ifndef MML2_GALGALFUMMI_TONGUE_H
#define MML2_GALGALFUMMI_TONGUE_H

#include "entity.h"

typedef struct GalgalfummiTongueHead {
    struct EntityBody *owner;
    uint16_t flags;
    int16_t timer;
    uint8_t _08[16];
    uint8_t *segments[16];
} GalgalfummiTongueHead;

typedef union GalgalfummiTongueModel {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, pitchAcceleration)];
        int16_t pitch;
        int16_t heading;
    } aim;
    struct {
        uint8_t _00[offsetof(Model, matrix.rotation)];
        GalgalfummiTongueHead tongueHead;
    } work;
} GalgalfummiTongueModel;

void GalgalfummiTongue_FollowParentMatrix(Model *self);
void GalgalfummiTongue_UpdateSegmentChain(uint8_t *head);
void GalgalfummiTongue_UpdateHitSphereAndDraw(Model *self);

#endif
