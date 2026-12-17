#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "gemeinschaft_energy_ball_init.h"
#include "gemeinschaft_energy_ball_work.h"
#include "models_misc.h"
#include "random.h"
#include "sound_names.h"

/* 0x800FDA98 */
CollisionShape g_gemeinschaftEnergyBallCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F95EC */
void GemeinschaftEnergyBall_Init(Model *self)
{
    signed char i;
    GemeinschaftEnergyBallWork *work = GEMEINSCHAFT_ENERGY_BALL_WORK(self);
    GemeinschaftEnergyBallData *data = (GemeinschaftEnergyBallData *)&self->data;
    data->size = 0;
    data->colorCode = 0x2e808080;
    self->collisionShape = &g_gemeinschaftEnergyBallCollisionShape;
    self->state++;
    i = 0;
    do {
        work->delays[i] = i << 1;
        work->values.sprites.spriteSizes[i] = (short)((NEXT_RANDOM2() & 0xf) + 32);
        work->values.sprites.yawAngles[i] = (i * 256 + ANGLE_315) & ANGLE_MASK;
        work->values.sprites.pitchAngles[i] = (short)((NEXT_RANDOM2() & 0x1ff) - 255);
        work->values.sprites.distances[i] = 384;
        i++;
    } while (i < 5);
    work->ringRadius = 1;
    data->ringAngle = NEXT_RANDOM2() & ANGLE_MASK;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    work->collisionTimer = 60;
    GemeinschaftEnergyBall_FadeInAndShootAtPlayer(self);
    PlaySoundAt(SOUND_GEMEINSCHAFT_ENERGY_BALL_APPEAR, &self->position.coordinates);
}
