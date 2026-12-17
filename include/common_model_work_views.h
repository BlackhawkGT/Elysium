#ifndef MML2_COMMON_MODEL_WORK_VIEWS_H
#define MML2_COMMON_MODEL_WORK_VIEWS_H

#include "entity.h"
#include "explosion_work.h"
#include "models_misc.h"
#include "player_status_particle_work.h"
#include "player_status_spark_work.h"
#include "reflector_spark.h"

typedef union CommonModelWorkData {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, model)];
        ExplosionWork work;
    } explosion;
    struct {
        uint8_t _00[offsetof(Model, model)];
        SparkleCountData work;
    } sparkleCount;
    struct {
        uint8_t _00[offsetof(Model, entityCollision)];
        uint8_t work[96];
    } hitSparks;
    struct {
        uint8_t _00[offsetof(Model, entityCollision)];
        ReflectorSpark work[12];
    } reflectorSparks;
    struct {
        uint8_t _00[offsetof(Model, entityCollision)];
        signed char work[96];
    } busterCannonBurst;
    struct {
        uint8_t _00[offsetof(Model, mapCollision)];
        PlayerStatusParticleWork work;
    } statusParticles;
    struct {
        uint8_t _00[offsetof(Model, mapCollision)];
        PlayerStatusSparkWork work;
    } statusSparks;
} CommonModelWorkData;

#define COMMON_MODEL_WORK_DATA(model) ((CommonModelWorkData *)(model))

#endif
