#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hover_gustaff.h"
#include "hover_gustaff_state_calls.h"

/* 0x800ECE50 */
void HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    uint16_t savedHeading;
    uint8_t targetIndex;
    uint32_t facingTarget;
    uint32_t collision;
    int distanceXZ;
    uint32_t result;
    switch (self->phase) {
        case 0:
            data->target = HoverGustaff_PickTarget(self);
            if (data->target == 0xff)
                break;
            self->phase++;
            break;
        case 1:
            targetIndex = data->target;
            if ((signed char)g_actors[targetIndex].flags != 0) {
                targetIndex = HoverGustaff_PickTarget(self);
                if (targetIndex == 0xff)
                    break;
                if (data->target != targetIndex) {
                    facingTarget =
                        IsInFacingArc((struct EntityBody *)self, &g_actors[targetIndex].position.coordinates, 256);
                    if ((((signed char)facingTarget != 0) || ((data->statusData.bytes.statusLow & 4) != 0)) ||
                        ((g_actors[data->target].spawn.settings.spawnSetting4 & 1) != 0)) {
                        data->target = targetIndex;
                    }
                }
                distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_actors[data->target].position.coordinates);
                if (((int)distanceXZ < 512) && ((g_actors[data->target].spawn.settings.spawnSetting4 & 2) != 0)) {
                    result = HoverGustaff_ApproachTarget(self);
                    if ((signed char)result != 0)
                        break;
                }
                result = GetHeadingTo(&g_actors[data->target].position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, (int)(short)result, 32);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & COLLISION_WALL) == 0)
                    break;
                savedHeading = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, collision);
                data->savedHeadingData.heading.targetHeading = self->rotation.heading;
                self->rotation.heading = savedHeading;
                self->phase++;
                break;
            }
            self->phase = 0;
            break;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->savedHeadingData.heading.targetHeading, 32) == 0)
                self->phase = 0;
            break;
    }
    RaiseAreaSignal(data->areaSignal, 1 << data->target);
}
