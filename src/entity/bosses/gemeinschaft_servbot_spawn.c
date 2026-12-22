#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"

/* Called without a prototype, so it is declared as returning int. */
int TransformPointByModelPart(void *object, int part, void *offset, void *output);

/* 0x800F0250 */
void Gemeinschaft_CalincaTundra_SpawnServbot(Actor *gemeinschaft, char servbotVariant)
{
    Actor *servbot;
    PaddedShortVector hatchPoint;
    PaddedShortVector spawnPoint;

    servbot = CreateActor();
    if (servbot != 0) {
        servbot->flags = 1;
        servbot->type = 0xb;
        servbot->subtype = 1;
        servbot->variant = servbotVariant;
        servbot->statsRow = 0;
        servbot->spawnFlags |= 2;
        servbot->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        if (servbotVariant == 0) {
            hatchPoint.x = -128;
            hatchPoint.y = 43;
            hatchPoint.z = 576;
        } else {
            hatchPoint.y = 320;
            hatchPoint.x = 0;
            hatchPoint.z = 576;
        }
        TransformPointByModelPart(gemeinschaft, 2, &hatchPoint, &spawnPoint);
        servbot->position.components.x.value = spawnPoint.x << 16;
        servbot->position.components.y.value = spawnPoint.y << 16;
        servbot->position.components.z.value = spawnPoint.z << 16;
        servbot->rotation.roll = 0;
        servbot->rotation.pitch = 0;
        servbot->rotation.heading = gemeinschaft->rotation.heading;
        servbot->pitchSpeed = g_servbotExtraTumbleSpeeds[servbot->index & 0xf] + 120;
    }
}
