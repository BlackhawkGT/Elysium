#include "sera_particle_work.h"
#include "struct_copies.h"

/* Called without a prototype, so it is declared as returning int. */
int TransformPointByModelPart(void *object, int part, void *offset, void *output);

/* 0x800EEFF8 */
PaddedShortVector SeraBeamCharge_GetPart7Point(Model *unused, SeraParticleWork *data)
{
    struct {
        PaddedShortVector offset, result;
    } work;
    work.offset.x = 0;
    work.offset.y = 64;
    work.offset.z = -192;
    TransformPointByModelPart(data->owner, 7, &work.offset, &work.result);
    return work.result;
}
