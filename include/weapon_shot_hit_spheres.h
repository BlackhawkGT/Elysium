#ifndef MML2_WEAPON_SHOT_HIT_SPHERES_H
#define MML2_WEAPON_SHOT_HIT_SPHERES_H

struct Effect;
struct PlayerWeaponData;

#define HIT_CLASS_PLAYER_ATTACK 0x200000

void MegaBusterShot_AddHitSphere(struct Effect *self, struct PlayerWeaponData *data);

#endif
