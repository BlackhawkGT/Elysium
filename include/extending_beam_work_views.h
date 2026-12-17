#ifndef MML2_EXTENDING_BEAM_WORK_VIEWS_H
#define MML2_EXTENDING_BEAM_WORK_VIEWS_H

#include "entity.h"
#include "extending_beam_work.h"
#include "hit_record.h"
#include "struct_copies.h"

typedef union ExtendingBeamWorkData {
    ExtendingBeamWork work;
    HitRecord hitRecord;
} ExtendingBeamWorkData;

typedef union ExtendingBeamModel {
    Model model;
    struct {
        uint8_t unused[offsetof(Model, matrix)];
        ExtendingBeamWorkData storage;
    } beam;
    struct {
        uint8_t unused[offsetof(Model, rotation)];
        int16_t angles[4];
    } rotation;
} ExtendingBeamModel;

#define BEAM_WORK(model) (&((ExtendingBeamModel *)(model))->beam.storage.work)

typedef struct BeamStack {
    EntityMatrix matrix;
    PaddedShortVector start;
    PaddedShortVector playerPoint;
    EntityPosition savedPosition;
} BeamStack;

void DrawStripHead(Model *model);
void DrawStripSegments(Model *model);

#endif
