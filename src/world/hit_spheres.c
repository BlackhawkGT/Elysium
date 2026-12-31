#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "hit_sphere.h"
#include "hit_sphere_pairs.h"
#include "hit_spheres.h"
#include "main_workspaces.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "ps1_libgte.h"

/* 0x8006B238 */
uint8_t g_hitClassCollisions[8] = {
    0x36, /* class 0 */
    0x2C, /* class 1 */
    0xC6, /* class 2 */
    0x84, /* class 3 */
    0x44, /* class 4 */
    0xFE, /* class 5 */
    0xA4, /* class 6 */
    0x00  /* class 7 */
};

uint32_t g_hitSphereCount;

/* 0x8004279C */
int AddHitCapsule(short *start, int startRadius, short *end, int endRadius, HitRecord *hit, uint32_t id,
                  uint32_t attack)
{
    HitSphere *sphere;
    uint32_t idBits;
    uint32_t hi;
    if (g_hitSphereCount >= 95) {
        return -1;
    }
    sphere = &g_hitSpheres[g_hitSphereCount];
    sphere->x = start[0];
    sphere->y = start[1];
    sphere->z = start[2];
    idBits = id & 0xfe00;
    sphere->shape = idBits | startRadius;
    /* The low 19 bits hold the word address of hit. */
    hi = (id & 0xfff80000) | HitRecordNumber(hit);
    sphere->id = hi;
    sphere->attack = attack;
    sphere->lastX = hit->x;
    sphere->lastZ = hit->z;
    sphere++;
    sphere->x = end[0];
    sphere->y = end[1];
    sphere->z = end[2];
    sphere->shape = idBits | endRadius;
    sphere->id = hi;
    sphere->attack = attack;
    sphere->lastX = hit->x;
    sphere->lastZ = hit->z;
    g_hitSphereCount += 2;
    return 0;
}

/* 0x80042700 */
int AddHitSphere(int16_t *vector, HitRecord *work, uint32_t packet, uint32_t model)
{
    HitSphere *sphere;
    if (g_hitSphereCount >= 96) {
        return -1;
    }
    sphere = &g_hitSpheres[g_hitSphereCount];
    sphere->x = vector[0];
    sphere->y = vector[1];
    sphere->z = vector[2];
    sphere->shape = (int16_t)packet;
    /* The low 19 bits hold the word address of work. */
    sphere->id = (packet & 0xfff80000) | HitRecordNumber(work);
    sphere->attack = model;
    sphere->lastX = work->x;
    sphere->lastZ = work->z;
    g_hitSphereCount++;
    return 0;
}

/* 0x80042890 */
void ProcessHitSpheres(void)
{
    uint32_t count;
    uint32_t i;
    uint32_t j;
    uint32_t classMask;
    uint32_t ownerMask;
    uint32_t collisionBit;
    count = g_hitSphereCount;
    g_hitSphereCount = 0;
    UpdateLockOnTargets(count, 0xe00000);
    classMask = 0xe00000;
    ownerMask = 0xff000000;
    collisionBit = 0x80;
    if (count < 2)
        return;
    for (i = 0; i < count - 1;) {
        uint32_t key;
        int step;
        uint8_t *mask;
        key = g_hitSpheres[i].id;
        step = ((g_hitSpheres[i].shape & 0x3000) != 0) + 1;
        for (j = i + step; j < count; j++) {
            mask = &g_hitClassCollisions[(key & classMask) >> 21];
            if (((*mask << ((g_hitSpheres[j].id & classMask) >> 21)) & collisionBit) != 0 &&
                ((key ^ g_hitSpheres[j].id) & ownerMask) != 0) {
                TestHitPair((int *)&i, (int *)&j);
            }
        }
        i += step;
    }
}

/* 0x80042A00 */
uint32_t TestHitPair(int *firstIndex, int *secondIndex)
{
    HitSphere *first, *second;
    int step1, step2;
    uint32_t firstShape, secondShape, firstResponse, secondResponse;
    uint32_t *out, flag;
    int i, j;
    int x, y, z, r;
    int points;
    step2 = 0xffff;
    step1 = 0xffff;
    first = &g_hitSpheres[*firstIndex];
    second = &g_hitSpheres[*secondIndex];
    firstShape = (first->shape & 0x3000) >> 12;
    firstResponse = first->shape & (HIT_RECORD_CONTACT_POINT | HIT_RECORD_ATTACKER_DIRECTION);
    *(uint32_t *)&firstStart.x = ((PackedPoint *)first)->packed.xy;
    firstStart.z = first->z;
    firstStart.r = (first->shape & 0x1ff) << 2;
    secondShape = (second->shape & 0x3000) >> 12;
    secondResponse = second->shape & (HIT_RECORD_CONTACT_POINT | HIT_RECORD_ATTACKER_DIRECTION);
    *(uint32_t *)&secondStart.x = ((PackedPoint *)second)->packed.xy;
    secondStart.z = second->z;
    secondStart.r = (second->shape & 0x1ff) << 2;
    firstBounds = firstStart;
    secondBounds = secondStart;
    if (firstShape != 0) {
        firstEnd = *(PairVec *)&first[1];
        firstEnd.r = (first[1].shape & 0x1ff) << 2;
        step1 = 8 >> firstShape;
        firstBounds.x = (firstStart.x + firstEnd.x) >> 1;
        firstBounds.y = (firstStart.y + firstEnd.y) >> 1;
        firstBounds.z = (firstStart.z + firstEnd.z) >> 1;
        x = firstEnd.x - firstStart.x;
        y = firstEnd.y - firstStart.y;
        z = firstEnd.z - firstStart.z;
        firstBounds.r = (SquareRoot0(x * x + y * y + z * z) >> 1) + firstStart.r + firstEnd.r;
    }
    if (secondShape != 0) {
        secondEnd = *(PairVec *)&second[1];
        secondEnd.r = (second[1].shape & 0x1ff) << 2;
        step2 = 8 >> secondShape;
        secondBounds.x = (secondStart.x + secondEnd.x) >> 1;
        secondBounds.y = (secondStart.y + secondEnd.y) >> 1;
        secondBounds.z = (secondStart.z + secondEnd.z) >> 1;
        x = secondEnd.x - secondStart.x;
        y = secondEnd.y - secondStart.y;
        z = secondEnd.z - secondStart.z;
        secondBounds.r = (SquareRoot0(x * x + y * y + z * z) >> 1) + secondStart.r + secondEnd.r;
        ++*secondIndex;
    }
    i = firstBounds.r + secondBounds.r;
    r = i * 2;
    if ((uint32_t)(firstBounds.x - secondBounds.x + i) <= (uint32_t)r &&
        (uint32_t)(firstBounds.y - secondBounds.y + i) <= (uint32_t)r &&
        (uint32_t)(firstBounds.z - secondBounds.z + i) <= (uint32_t)r) {
        points = 9;
        i = 0;
        do {
            j = 0;
            do {
                x = ((firstStart.x * (8 - i) + firstEnd.x * i) - (secondStart.x * (8 - j) + secondEnd.x * j)) / 8;
                y = ((firstStart.y * (8 - i) + firstEnd.y * i) - (secondStart.y * (8 - j) + secondEnd.y * j)) / 8;
                z = ((firstStart.z * (8 - i) + firstEnd.z * i) - (secondStart.z * (8 - j) + secondEnd.z * j)) / 8;
                r = (firstStart.r * (8 - i) + firstEnd.r * i + secondStart.r * (8 - j) + secondEnd.r * j) / 8;
                if (x * x + y * y + z * z <= r * r) {
                    out = (uint32_t *)((uintptr_t)HitRecordAt(first->id & 0x7ffff));
                    flag = *out;
                    flag |= second->attack & 0xfff000;
                    if ((int)((first->attack & 0xff000000) << ((second->id >> 21) & 7)) >= 0)
                        flag = CombineHitSphereDamage(first, second, flag);
                    *out = flag;
                    switch (firstResponse) {
                        case HIT_RECORD_CONTACT_POINT:
                            if (secondShape == 0) {
                                ((short *)out)[4] = secondStart.x;
                                ((short *)out)[5] = secondStart.y;
                                ((short *)out)[6] = secondStart.z;
                                ((short *)out)[7] = 0;
                            } else {
                                ((short *)out)[4] = (secondStart.x * (8 - j) + secondEnd.x * j) / 8;
                                ((short *)out)[5] = (secondStart.y * (8 - j) + secondEnd.y * j) / 8;
                                ((short *)out)[6] = (secondStart.z * (8 - j) + secondEnd.z * j) / 8;
                                ((short *)out)[7] = 1;
                            }
                            break;
                        case HIT_RECORD_ATTACKER_DIRECTION:
                            x = second->lastX - second->x;
                            z = second->lastZ - second->z;
                            out[2] = ratan2(x, z) & 0xffff;
                            out[2] |= SquareRoot0(x * x + z * z) << 16;
                            break;
                    }
                    out = (uint32_t *)((uintptr_t)HitRecordAt(second->id & 0x7ffff));
                    flag = *out;
                    flag |= first->attack & 0xfff000;
                    if ((int)((second->attack & 0xff000000) << ((first->id >> 21) & 7)) >= 0)
                        flag = CombineHitSphereDamage(second, first, flag);
                    *out = flag;
                    switch (secondResponse) {
                        case HIT_RECORD_CONTACT_POINT:
                            if (firstShape == 0) {
                                ((short *)out)[4] = firstStart.x;
                                ((short *)out)[5] = firstStart.y;
                                ((short *)out)[6] = firstStart.z;
                                ((short *)out)[7] = 0;
                            } else {
                                ((short *)out)[4] = (firstStart.x * (8 - i) + firstEnd.x * i) / 8;
                                ((short *)out)[5] = (firstStart.y * (8 - i) + firstEnd.y * i) / 8;
                                ((short *)out)[6] = (firstStart.z * (8 - i) + firstEnd.z * i) / 8;
                                ((short *)out)[7] = 1;
                            }
                            break;
                        case HIT_RECORD_ATTACKER_DIRECTION:
                            x = first->lastX - first->x;
                            z = first->lastZ - first->z;
                            out[2] = ratan2(x, z) & 0xffff;
                            out[2] |= SquareRoot0(x * x + z * z) << 16;
                            break;
                    }
                    return firstShape;
                }
                j += step2;
            } while (j < points);
            i += step1;
        } while (i < points);
    }
    return firstShape;
}

uint32_t g_hitSphereCount;

/* 0x800426F4 */
void ClearHitSpheres(void)
{
    g_hitSphereCount = 0;
}
