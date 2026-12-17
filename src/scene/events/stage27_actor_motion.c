#include "stage27_actor_motion.h"
#include "game_functions.h"

/* 0x800EDC48 */
void Barrell_SaulKadaRuinsB_UpdateMotion(Actor *self, EventScene *scene)
{
    BarrellSaulKadaRuinsBData *data = (BarrellSaulKadaRuinsBData *)&self->data;
    switch (scene->cue) {
        case 4:
            if (scene->cueTime >= 6 && scene->cueTime < 18) {
                self->rotation.heading -= 128;
            }
            break;
        case 7:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 5) {
                        self->animation = 30;
                        self->step++;
                        return;
                    }
                    return;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 31;
                        data->timer = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    if (++data->timer >= 101) {
                        if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                            self->animation = 32;
                            data->timer = 0;
                            self->step++;
                            return;
                        }
                    }
                    break;
                case 3:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 33;
                        self->step = 0;
                        return;
                    }
                    break;
            }
            break;
        case 8:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 10) {
                        self->animation = 34;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 35;
                        self->step = 0;
                        return;
                    }
                    break;
            }
            break;
        case 10:
            switch (self->step) {
                case 0:
                    if (scene->cueTime == 10) {
                        self->animation = 36;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 29;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    if (scene->cueTime >= 641 && scene->cueTime < 664) {
                        self->rotation.heading += 64;
                    }
                    break;
            }
            break;
    }
}

/* 0x800EDEA4 */
void Barrell_SaulKadaRuinsB_UpdateMovement(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 2:
            if (scene->cueTime >= 341 && scene->cueTime < 350) {
                self->rotation.heading += 64;
            }
            break;
        case 4:
            if (scene->cueTime >= 6 && scene->cueTime < 18) {
                self->rotation.heading += 64;
            }
            break;
        case 6:
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.coordinates.x.parts.units = -1024;
                self->rotation.heading = 2048;
                FIObjectPlaced(self); /* frame interpolation */
                self->position.coordinates.z.parts.units = 0;
                self->velocity.z = -256;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            break;
        case 7:
            self->state = 2;
            break;
    }
}

/* 0x800EDF8C */
void Barrell_SaulKadaRuinsB_UpdateEntrance(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 0:
            if (scene->cueTime >= 11 && scene->cueTime < 22) {
                self->rotation.heading -= 128;
            }
            break;
        case 1:
            if (self->step == 0) {
                if (scene->cueTime == 1) {
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.coordinates.x.parts.units = -1024;
                    self->position.coordinates.z.parts.units = 768;
                    self->rotation.heading = 2048;
                    self->step++;
                }
            }
            break;
    }
}
