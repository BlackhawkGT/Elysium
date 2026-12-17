#ifndef MML2_GLYDE_TOCHKA_TARGETING_H
#define MML2_GLYDE_TOCHKA_TARGETING_H
#include "entity.h"
int PickGlydeTochkaTarget(Actor *self, void **target);
uint8_t *GlydeTochka_FireArcShot(Actor *self, EntityBody *target);
uint8_t *GlydeTochka_FireAlternatingShot(Actor *self, int pitch);
#endif
