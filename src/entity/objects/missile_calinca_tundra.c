#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "hit_record.h"
#include "missile_calinca_states.h"
#include "scalar_types.h"

/* 0x800F609C */
void UpdateGemeinschaftGlydeCarShot(SceneObject *self)
{
    uint32_t result;
    uint32_t mapHit;
    result = g_gemeinschaftGlydeCarShotStates[self->state](self, HIT_RECORD_DATA(self));
    switch (result) {
        case 0:
            mapHit = TestEntityMapCollision(self);
            if ((int)mapHit < 0) {
                QueueMapPieceHit(mapHit, (uint16_t)self->spawn.values.spawnValue2 << 4);
                MoveEntityWithMapCollision((struct EntityBody *)self);
                ReplaceObjectWithStageUnit(self, 0);
                return;
            }
            if ((self->variant & 0x80) == 0) {
                QueueCollisionBody(self);
                return;
            }
            break;
        case 2:
            ReplaceObjectWithStageUnit(self, 1);
            return;
        case 3:
            RemoveObject(self);
        case 1:
        case 4:
            ReplaceObjectWithCommonUnit(self, 0);
    }
}
