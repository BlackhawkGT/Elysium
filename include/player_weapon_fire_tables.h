#ifndef MML2_PLAYER_WEAPON_FIRE_TABLES_H
#define MML2_PLAYER_WEAPON_FIRE_TABLES_H

#include "state_tables.h"

extern PlayerStateFunc g_specialWeaponFireActions[18];
extern PlayerStateFunc g_mainWeaponFireActions[3];

void FireHeldSpecialWeapon(struct Player *player);
void SwingBladeArm(struct Player *player);

#endif
