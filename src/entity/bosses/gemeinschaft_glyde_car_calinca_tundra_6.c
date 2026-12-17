#include "engurbot_glyde_car.h"
#include "entity.h"
#include "game_functions.h"
#include "glyde_car_core.h"
#include "glyde_car_steps.h"

/* 0x800F16D8 */
void GemeinschaftGlydeCar_CalincaTundra_RunStep(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    g_glydeCarSteps[self->step](self);
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL) != 0) {
        RaiseAreaSignal(data->areaSignal, 1);
    }
}
