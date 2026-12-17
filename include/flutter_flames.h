#ifndef MML2_FLUTTER_FLAMES_H
#define MML2_FLUTTER_FLAMES_H

#include "entity.h"
#include "scalar_types.h"

typedef struct FlutterFlameParticle {
    int16_t yOffset;
    signed char xOffset, zOffset;
    int16_t size;
    uint8_t frame, phase;
} FlutterFlameParticle;

typedef struct FlutterFlameWork {
    FlutterFlameParticle particles[18];
    uint8_t blinkTimer;
    uint8_t unused[19];
} FlutterFlameWork;

typedef union FlameModel {
    Model model;
    struct {
        EntityHeader header;
        EntityPositionData position;
        EntityPosition previousPosition;
        FlutterFlameWork flutterFlames;
    } flames;
} FlameModel;

typedef struct FlameTexture {
    uint16_t texturePage;
    uint16_t clut;
    uint16_t semiTransparent;
    uint16_t pad;
} FlameTexture;

#define MODEL_FLUTTER_FLAMES(e) (&((FlameModel *)(e))->flames.flutterFlames)

short FlutterFireFlames_UpdateParticles(Model *self);

#endif
