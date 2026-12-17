#include "frame_counter.h"
#include "birdbot.h"
#include "character_functions.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"
#include "model_part_transform_views.h"

/* 0x800E8A68 */
void UpdateBirdbot_Variant1(Actor *self)
{
    short hitCenter[3];
    short partPoint[4] = { 0, 0x28, -0x30, 0 };
    BirdbotData *data;
    EntityBody *player;
    EntityStats *stats;
    int bits;
    int previousMode;
    int flags;
    int playerDistance;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    data = BIRDBOT_DATA(self);
    player = &g_playerEntity;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    previousMode = data->nextAction;
    g_birdbotVariant1States[self->state](self);
    flags = 0;
    self->wasOnEntity = self->onEntity;
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    bits = data->moveFlags;
    if ((g_frameCounter & 1) != 0 && data->heldModelData.damage.damageTaken != 0) {
        data->heldModelData.damage.damageTaken--;
    }
    if (data->heldModelData.damage.partSet != 0) {
        data->heldModelData.damage.partSet--;
    }
    if ((bits & 0x40) == 0) {
        if ((data->contact & 8) != 0 &&
            (GetDistance3D(&self->position.coordinates, &player->position.coordinates) > g_drawDistance * 4 ||
             IsOffScreenAndFar(&self->position.coordinates, 0) != 0)) {
            RemoveActor(self);
            return;
        }
        if (self->position.components.y.parts.units > g_drawDistance * 2) {
            RemoveActor(self);
            return;
        }
    }
    playerDistance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if ((signed char)self->airborne != 0 &&
        (rcossin_tbl[128 * 2] * playerDistance >> 12) <
            self->position.components.y.parts.units - player->position.components.y.parts.units) {
        flags = 0x80000;
    }
    stats = g_entityStats[self->type] + 1;
    if (data->nextAction != previousMode) {
        switch (data->nextAction) {
            case 0:
                self->parts[2].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[6].display |= PART_HIDDEN;
                *(signed char *)&self->parts[7].display |= PART_HIDDEN;
                *(signed char *)&self->parts[8].display |= PART_HIDDEN;
                break;
            case 1:
                self->parts[2].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[6].display |= PART_HIDDEN;
                *(signed char *)&self->parts[7].display |= PART_HIDDEN;
                self->parts[8].display &= ~PART_HIDDEN;
                break;
            case 2:
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                self->parts[6].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[7].display |= PART_HIDDEN;
                *(signed char *)&self->parts[8].display |= PART_HIDDEN;
                break;
            case 3:
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                *(signed char *)&self->parts[6].display |= PART_HIDDEN;
                self->parts[7].display &= ~PART_HIDDEN;
                *(signed char *)&self->parts[8].display |= PART_HIDDEN;
                break;
        }
    }
    SetOriginalStackRootTransformCaller(0x1F800388, bits, flags); /* original stack */
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
        data->turnSteps = 0;
    }
    data->hitData.hit.flags = 0;
    data->hitData.hit.x = self->previousPosition.x.parts.units;
    data->hitData.hit.z = self->previousPosition.z.parts.units;
    if ((bits & 4) == 0) {
        hitCenter[0] = self->position.components.x.parts.units;
        hitCenter[1] = self->position.components.y.parts.units - 64;
        hitCenter[2] = self->position.components.z.parts.units;
        if ((bits & 0x10) == 0) {
            uint32_t hitFlags = flags | HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY;
            uint32_t hitSource = ((uint32_t)self->index << 24) | hitFlags;
            uint32_t hitStrength = stats->hitStrength << 9 | HIT_RECORD_CONTACT_POINT;
            AddHitSphere(hitCenter, &data->hitData.hit, hitSource | hitStrength | 0xc, stats->contactDamage | HIT_BODY);
            if ((bits & 2) != 0) {
                TransformPointByModelPart(self, 2, partPoint, hitCenter);
                AddHitSphere(hitCenter, &data->hitData.hit, (self->index << 24) | 0x60000a,
                             stats->shotDamage | HIT_ATTACK);
            }
        } else {
            AddHitSphere(hitCenter, &data->hitData.hit, (self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x20000c),
                         stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
        }
    }
    if (*(uint16_t *)&self->state != 2) {
        WriteOriginalStackBeforeShadow(self, 48, 256, 0, 64); /* original stack */
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
    if ((bits & 0x80) == 0) {
        QueueCollisionBody(self);
    }
}
