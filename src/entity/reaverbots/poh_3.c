#include "frame_counter.h"
#include "ps1_libc.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "poh.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EC7EC */
void Poh_Variant1_RiseFromGround(Actor *self)
{
    int random;
    PohData *data = (PohData *)&self->data;
    switch (self->phase) {
        case 0:
            if (self->variant == 1) {
                self->scale.y = 512;
                self->step = 1;
                self->phase = 0;
                self->velocity.z = -72;
                self->subPhase = 6;
                self->animation = 2;
                data->status = 0;
                return;
            }
            self->scale.y += 16;
            if (self->scale.y >= 544) {
                self->phase++;
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
            return;
        case 1:
            self->scale.y -= 8;
            if (self->scale.y <= 512) {
                self->scale.y = 512;
                self->phase++;
                data->timer = 0;
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
            return;
        case 2:
            if (++data->timer == 30) {
                self->phase++;
            }
            return;
        case 3:
            self->step = 1;
            self->phase = 0;
            self->velocity.z = -72;
            switch (self->variant) {
                case 0:
                    random = rand();
                    self->subPhase = (uint8_t)random & 0x1f;
                    self->animation = 0;
                    break;
                case 1:
                    self->subPhase = 6;
                    self->animation = 2;
                    break;
                case 2:
                    self->subPhase = 0;
                    self->animation = 2;
                    break;
            }
            data->status = 0;
            return;
        default:
            return;
    }
}
