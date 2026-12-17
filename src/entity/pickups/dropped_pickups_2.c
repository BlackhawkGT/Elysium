#include "dropped_pickups.h"
#include "flag_names.h"
#include "game_functions.h"
#include "random.h"
#include "scene_entity_functions.h"

/* 0x8003A01C */
void ThrowPickups(EntityPosition *position, uint32_t *velocity, int dropKind)
{
    int row;
    int pickupCount;
    int pickupIndex;
    int chanceOffset;
    int rowOffset;
    uint8_t *drops;
    uint8_t *chance;
    uint32_t *randomSeed;
    uint32_t randomXor;
    int kind;
    if (IsGameFlagSet(FLAG_IN_DIGGER_TEST) == 0) {
        drops = (uint8_t *)g_dropTables[dropKind];
        row = 0;
        randomSeed = &g_randomSeed;
        randomXor = RANDOM_SEED_XOR;
        chanceOffset = 7;
        do {
            kind = 0;
            rowOffset = row * 8;
            do {
                pickupCount = drops[rowOffset + kind];
                for (pickupIndex = 0; pickupIndex < pickupCount; pickupIndex++) {
                    chance = drops + chanceOffset;
                    if ((row <= 0) || (*randomSeed = (*randomSeed * 2 + (*randomSeed >> 31) + 1) ^ randomXor,
                                       (*randomSeed & 0xff) <= (uint32_t)*chance)) {
                        ThrowPickup(position, velocity, row, kind);
                    }
                }
                kind++;
            } while (kind < 7);
            row++;
            chanceOffset += 8;
        } while (row < 3);
    }
}
