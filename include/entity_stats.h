#ifndef MML2_ENTITY_STATS_H
#define MML2_ENTITY_STATS_H

#include "scalar_types.h"

typedef struct EntityStats {
    uint8_t life;
    uint8_t contactDamage;
    uint8_t attackDamage;
    uint8_t shotDamage;
    uint8_t hitStrength;
    uint8_t dropTable;
    uint8_t _06;
    uint8_t _07;
    uint8_t stunDamage;
    union {
        uint8_t hitRadius;
        uint8_t damageLimit;
        uint8_t hitReputationCost;
        uint8_t shotLifetime;
    } hitRadiusData;
    uint8_t reputationCost;
    union {
        uint8_t secondAttackDamage;
        uint8_t heavyHitReputationCost; /* Shu */
    } secondAttackDamageData;
    union {
        uint8_t bytes[4];
        struct {
            uint8_t hitReputationCost; /* times 4, taken from the reputation when the player hits it */
        } shu;
        struct {
            uint8_t staggerDamage; /* a hit of twice this staggers it */
            uint8_t missileExplosionDamage;
        } blitzkrieg;
        struct {
            uint8_t bulletDamage;
            uint8_t electricShotDamage;
            uint8_t knockdownShotDamage;
        } klaymoor;
    } typeValues;
} EntityStats;

#endif
