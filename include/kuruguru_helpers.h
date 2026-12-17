#ifndef MML2_KURUGURU_HELPERS_H
#define MML2_KURUGURU_HELPERS_H

#include "kuruguru_steps.h"

#define KURUGURU_LANDED 0x04
#define KURUGURU_OFF_LEDGE 0x08
#define KURUGURU_IGNORES_DAMAGE 0x02
#define KURUGURU_HURTS_ON_TOUCH 0x10
#define KURUGURU_BOUNCES 0x40

void Kuruguru_TumbleAfterThrow(Actor *self);

#endif
