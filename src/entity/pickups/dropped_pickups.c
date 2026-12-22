#include "angles.h"
#include "dropped_pickups.h"
#include "entity.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "game_functions.h"
#include "pickup_throw_velocity.h"
#include "random.h"
#include "scene_entity_functions.h"

/* 0x80039EA4 */
void DropPickups(EntityPosition *position, int dropKindThenRow)
{
    Model *pickup;
    int dropCount;
    int pickupIndex;
    int kind;
    int row;
    int rowOffset;
    int chanceOffset;
    uint8_t *drops;
    uint8_t *chance;
    uint32_t randomSeed;
    if (IsGameFlagSet(FLAG_IN_DIGGER_TEST) == 0) {
        drops = (uint8_t *)g_dropTables[dropKindThenRow];
        row = 0;
        do {
            kind = 0;
            rowOffset = row * 8;
            chanceOffset = rowOffset + 7;
            chance = drops + chanceOffset;
            do {
                dropCount = drops[rowOffset + kind];
                for (pickupIndex = 0; pickupIndex < dropCount; pickupIndex++) {
                    if (((row <= 0) || (randomSeed = g_randomSeed, g_randomSeed = NEXT_RANDOM_SEED2(randomSeed),
                                        (g_randomSeed & 0xff) <= (uint32_t)*chance)) &&
                        (pickup = CreateCommonModel(), pickup != 0)) {
                        pickup->flags = 1;
                        pickup->type = 0;
                        pickup->spawnFlags |= 5;
                        pickup->variant = 0;
                        pickup->position.coordinates = *position;
                        pickup->spawn.settings.spawnSetting = (uint8_t)row;
                        pickup->spawn.settings.spawnSetting2 = (char)kind;
                    }
                }
                kind++;
            } while (kind < 7);
            row++;
        } while (row < 3);
    }
}

/* 0x8003A164 */
void ThrowPickup(EntityPosition *position, uint32_t *velocity, int row, int kind)
{
    int isGameFlagSet;
    Model *pickup;
    uint32_t seed;
    uint16_t throwHeading;
    isGameFlagSet = IsGameFlagSet(FLAG_IN_DIGGER_TEST);
    if (isGameFlagSet == 0) {
        pickup = CreateCommonModel();
        if (pickup != 0) {
            pickup->flags = 1;
            pickup->spawnFlags |= 5;
            pickup->type = 0;
            pickup->variant = 1;
            pickup->position.coordinates = *position;
            *(PickupThrowVelocity *)&pickup->velocity = *(PickupThrowVelocity *)velocity;
            throwHeading = pickup->travelHeadingData.throwHeading;
            if ((pickup->travelHeadingData.throwHeading & 0x8000) != 0) {
                seed = NEXT_RANDOM_SEED2(g_randomSeed);
                g_randomSeed = NEXT_RANDOM_SEED2(seed);
                throwHeading = (throwHeading & ANGLE_MASK) + (seed & 0xff) + -127;
                pickup->rotation.heading = g_pickupThrowTurns[g_randomSeed & 7] + throwHeading;
            } else {
                uint32_t randomSeed;
                randomSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                g_randomSeed = randomSeed;
                pickup->rotation.heading = randomSeed & ANGLE_MASK;
            }
            pickup->spawn.settings.spawnSetting = row;
            pickup->spawn.settings.spawnSetting2 = kind;
        }
    }
}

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
