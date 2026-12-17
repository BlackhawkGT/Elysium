#ifndef MML2_EXPLOSION_BLAST_H
#define MML2_EXPLOSION_BLAST_H

#include "blast_ring_work.h"
#include "entity.h"
#include "hit_record.h"

typedef struct ExplosionBlastData {
    HitRecord hit;
    Unit *unit;
    BlastScriptStep *script;
    int16_t baseSize;
    int16_t swing;
    uint32_t color;
    int16_t timer;
    int16_t hitRadius;
    uint8_t phase;
    uint8_t _1D[3];
} ExplosionBlastData;

#define EXPLOSION_BLAST_DATA(e) ((ExplosionBlastData *)&(e)->data)

typedef struct ExplosionBlastSettings {
    uint16_t baseSize;
    uint16_t swing;
    uint16_t sizeStep;
    uint16_t hitRadius;
    signed char phaseStep;
    uint8_t color[3];
} ExplosionBlastSettings;

extern ExplosionBlastSettings g_explosionBlastSettings[18];
extern BlastScriptStep *g_explosionBlastScripts[5];

void ExplosionBlast_Init(SceneObject *self);
void ExplosionBlast_Update(SceneObject *self);
void ExplosionBlast_Swing(SceneObject *self);
void ExplosionBlast_SpawnFromScript(SceneObject *self);

#endif
