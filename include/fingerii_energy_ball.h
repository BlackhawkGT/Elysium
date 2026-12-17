#ifndef MML2_FINGERII_ENERGY_BALL_H
#define MML2_FINGERII_ENERGY_BALL_H

#include "collision_shape.h"
#include "entity.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* What the energy ball's sprite drawing keeps in fast memory, from 0x1F8000C0. */
typedef struct EnergyBallWork {
    ShortVector point; /* the sprite being drawn */
    uint8_t _06[0x1A];
    LongVector moveStep; /* 0x20 - the ball's move this frame */
    uint8_t _30[0xB8];
    union {
        uint32_t word;
        struct {
            uint8_t red, green, blue, code;
        } channels;
    } glowColor;             /* 0xE8 - halved for each trail sprite */
    uint32_t glowCornerY;    /* 0xEC */
    EntityPosition aimPoint; /* 0xF0 - where the ball flies, near the player */
    uint8_t _FC[4];
    uint32_t textureCoords; /* 0x100 */
    uint32_t tpageAndClut;  /* 0x104 */
} EnergyBallWork;

#define g_energyBallWork (*(EnergyBallWork *)FAST_MEMORY(0x1F8000C0))

#define g_energyBallTextureUv (*(uint16_t *)FAST_MEMORY(0x1F8001C0))
#define g_energyBallTextureWidth (*(uint8_t *)FAST_MEMORY(0x1F8001C2))
#define g_energyBallTextureHeight (*(uint8_t *)FAST_MEMORY(0x1F8001C3))
#define g_energyBallTpage (*(uint16_t *)FAST_MEMORY(0x1F8001C4))
#define g_energyBallClut (*(uint16_t *)FAST_MEMORY(0x1F8001C6))

extern SceneObjectFunc g_fingeriiEnergyBallVariantUpdates[];
extern int16_t g_fingeriiEnergyBallSizes[2];
extern uint32_t g_fingeriiEnergyBallTextureCoords[2];
extern CollisionShape g_fingeriiEnergyBallCollisionShapes[2];

#endif
