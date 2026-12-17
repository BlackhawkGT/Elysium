#ifndef MML2_PL00R01_H
#define MML2_PL00R01_H

#include "collision_shape.h"
#include "entity.h"
#include "player_struct.h"
#include "state_tables.h"

/* Neither version ever loads PL00R01.BIN, which holds a cut special weapon: a shot MegaMan throws by hand.
   The file was built against an older main program and GAME.BIN, so the helpers it calls sit at addresses that hold
   other code in the released files. Each Pl00R01 helper is named after the released function its calls match. */

typedef struct UnusedThrownShot {
    EntityBody body;
    uint8_t _74[0x64];
    uint32_t hit;
    uint16_t hitX;
    uint16_t hitZ;
} UnusedThrownShot;

/* The older build's Player struct, with only the members this shot reads. */
typedef struct Pl00R01Player {
    uint8_t _00[0x28];
    EntityRotation rotation;
    uint8_t _2E[0xDA];
    uint16_t weaponFireFlags;
    uint8_t _10A[0x30];
    int16_t specialWeaponShotCost;
    int16_t specialWeaponEnergy;
    uint8_t _13E[0x37E];
    PartPosition handPosition;
} Pl00R01Player;

extern Pl00R01Player g_pl00R01Player;
extern CollisionShape g_unusedThrownShotCollisionShape;
extern CollisionCylinder g_unusedThrownShotExtraCollisionShapes[1];
extern void (*g_unusedThrownShotStates[])(UnusedThrownShot *self);

int Pl00R01PlaySoundAt(int sound, EntityPositionData *position);                                  /* 0x8001F754 */
int Pl00R01AttachEntityModelDefault(UnusedThrownShot *self);                                      /* 0x80035054 */
EntityBody *Pl00R01CreateStageObject(void);                                                       /* 0x800357E8 */
void Pl00R01RemoveEffect(EntityBody *self);                                                       /* 0x80035B58 */
void Pl00R01MoveEntityLocal(UnusedThrownShot *self, int velocityX, int velocityY, int velocityZ); /* 0x80037FE4 */
void Pl00R01MovePositionByRotation(EntityPosition *position, EntityRotation *rotation, int velocityX, int velocityY,
                                   int velocityZ);                                             /* 0x80038148 */
void Pl00R01AddHitSphere(ShortVector *position, uint32_t *hit, uint32_t flags, uint32_t mask); /* 0x8003895C */
int Pl00R01GetEntityFloorHeight(EntityBody *self);                                             /* 0x800B1F40 */
int Pl00R01TestEntityMapCollision(UnusedThrownShot *self);                                     /* 0x800B23F0 */
int Pl00R01ReflectAnglesOnCollision(EntityRotation *rotation, int value);                      /* 0x800B3E0C */
int Pl00R01MoveEntityWithMapCollision(UnusedThrownShot *self);                                 /* 0x800B3EB4 */
int Pl00R01GetWeaponAttack(Pl00R01Player *player, int weapon);                                 /* 0x800C9F1C */
int Pl00R01GetWeaponRange(Pl00R01Player *player, int weapon);                                  /* 0x800C9F84 */
int Pl00R01GetLiftedEntityRelease(UnusedThrownShot *self);                                     /* 0x800CA24C */
int Pl00R01TryPlayerLiftEntity(UnusedThrownShot *self, int anim);                              /* 0x800CA2B0 */
void Pl00R01PlaceLiftedEntity(UnusedThrownShot *self);                                         /* 0x800CA2FC */

#endif
