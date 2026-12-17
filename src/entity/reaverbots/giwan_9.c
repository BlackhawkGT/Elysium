#include "ps1_libgte.h"
#include "entity_views.h"
#include "giwan_attack.h"
#include "game_functions.h"
#include "libgte.h"
#include "player_struct.h"
#include "sound_names.h"
#include <INLINE_C.H>
#include "entity_model_parts.h"

/* 0x800EB430 */
void Giwan_StrikeWithAnimation6(Actor *self)
{
    PartPosition *part5Position;
    PartPosition *part9Position;
    int flags;
    struct {
        union {
            MATRIX matrix;
            struct {
                uint32_t firstRowXY;
                uint32_t firstRowZSecondRowX;
                uint32_t secondRowYZ;
                uint32_t thirdRowXY;
                uint32_t thirdRowZSpare;
            } rotationPairs;
        } transform;
        short strikePoint[4];
        int reach[4];
    } work;
    flags = (signed char)self->animationEvents;
    if (self->subPhase == 0) {
        self->subPhase = 1;
        self->animation = 6;
        flags = 0;
    }
    work.transform.rotationPairs.firstRowXY = 4096;
    work.transform.rotationPairs.firstRowZSecondRowX = 0;
    work.transform.rotationPairs.secondRowYZ = 4096;
    work.transform.rotationPairs.thirdRowXY = 0;
    work.transform.rotationPairs.thirdRowZSpare = 4096;
    work.transform.matrix.translation[0] = 0;
    work.transform.matrix.translation[1] = 0;
    work.transform.matrix.translation[2] = 0;
    RotMatrixY(self->rotation.heading, &work.transform.matrix);
    gte_SetRotMatrix(&work.transform.matrix);
    gte_SetTransMatrix(&work.transform.matrix);
    *(int *)work.strikePoint = 0;
    work.strikePoint[2] = -100;
    gte_ldv0(work.strikePoint);
    gte_rt();
    gte_stlvnl(work.reach);
    part5Position = GetModelPartPosition(self, 5);
    part9Position = GetModelPartPosition(self, 9);
    work.strikePoint[0] = (part5Position->x + part9Position->x) >> 1;
    work.strikePoint[1] = part5Position->y;
    work.strikePoint[2] = (part5Position->z + part9Position->z) >> 1;
    work.strikePoint[0] += (short)work.reach[0];
    work.strikePoint[1] += (short)work.reach[1];
    work.strikePoint[2] += (short)work.reach[2];
    if ((flags & 1) != 0) {
        Giwan_AddAttackHitSphere(self, work.strikePoint, 256);
    }
    if ((flags & 2) != 0) {
        Giwan_SpawnExplosionBlast(0x80, work.strikePoint[0], self->position.components.y.parts.units,
                                  work.strikePoint[2]);
        PlaySoundAt(SOUND_GIWAN_STRIKE6_BLAST, &self->position.coordinates);
        StartCameraShakeAtShortPosition(7680, 768, 512, 4096, work.strikePoint);
    }
    if ((flags & 4) != 0) {
        if (Giwan_SmashMapPieceWithShake(self, work.strikePoint, 0) != 0) {
            ENTITY_START_PHASE(self, 5);
            self->animation = 14;
        }
    }
    Giwan_ReactToHit(self);
}
