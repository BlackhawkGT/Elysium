#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "puurian_harin_miroc.h"
#include "random.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t z;
} ShortPoint;

/* 0x800F55E0 */
void Puurian_SpawnExplosivePodFromMouth(Actor *self, int variant)
{
    ShortPoint mouthPoint;
    int riseJitter;
    int headingJitter;
    PuurianData *data;
    SceneObject *pod;
    pod = CreateStageObject();
    if (pod != 0) {
        data = PUURIAN_DATA(self);
        GetPointAlongModelPart(self, 1, 16, &mouthPoint);
        riseJitter = (NEXT_RANDOM2() & 0x1ff) - 256;
        headingJitter = ((NEXT_RANDOM2() & 0x7f80) >> 6) - 256;
        pod->flags = 1;
        pod->type = 0xd;
        pod->variant = variant;
        pod->spawnFlags |= 2;
        pod->position.components.x.parts.units = mouthPoint.x;
        pod->position.components.y.parts.units = mouthPoint.y;
        pod->position.components.z.parts.units = mouthPoint.z;
        pod->rotation.pitch = 0;
        pod->rotation.heading = (headingJitter + (self->rotation.heading + data->headTurn)) & ANGLE_MASK;
        pod->rotation.roll = 0;
        pod->velocity.x = 0;
        pod->velocity.y = riseJitter + (rcossin_tbl[(data->headPitch & ANGLE_MASK) * 2] * 0x380 >> 12);
        /* rcossin_tbl holds sine, cosine pairs; this reads the cosine. */
        pod->velocity.z = (&rcossin_tbl[1])[(data->headPitch & ANGLE_MASK) * 2] * -0x380 >> 12;
        if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
            pod->velocity.y += 512;
        } else if (data->playerDistance > 512) {
            pod->velocity.y -= 128;
        }
        pod->acceleration.x = 0;
        pod->acceleration.y = 16;
        pod->acceleration.z = 0;
        pod->spawn.spawnSettings = 0;
    }
}
