#ifndef MML2_ENTITY_VIEWS_H
#define MML2_ENTITY_VIEWS_H

#include "entity.h"
#include "common_unit_work.h"
#include "struct_copies.h"
#include "sera_missile_glow_work.h"
#include "sera_particle_work.h"

typedef union ActorValues {
    Actor object;
    struct {
        uint8_t _00[0xA];
        uint16_t phasePair;
    } state;
    struct {
        uint8_t _00[offsetof(Actor, velocity.x)];
        uint32_t xy;
        union {
            uint32_t zAndTypeWork;
            struct {
                int16_t z;
                int16_t typeWorkWord;
            } parts;
        } tail;
    } velocity;
    struct {
        uint8_t _00[offsetof(Actor, pitchSpeed)];
        uint16_t pitchSpeed;
        int16_t turnSpeed;
        uint16_t pitchAcceleration;
        int16_t turnAcceleration;
    } turning;
} ActorValues;

#define ACTOR_DATA(actor) ((ActorValues *)(actor))
#define ACTOR_PHASE_PAIR(actor) (((ActorValues *)(actor))->state.phasePair)

typedef union UnitStateWords {
    Unit unit;
    struct {
        uint8_t _00[0xA];
        uint16_t phasePair;
    } state;
} UnitStateWords;

typedef union EffectValues {
    Effect object;
    struct {
        uint8_t _00[offsetof(Effect, velocity.x)];
        uint32_t xy;
    } velocity;
    struct {
        uint8_t _00[offsetof(Effect, rotation.pitch)];
        EntityFacing current;
        EntityFacing previous;
    } facing;
    struct {
        uint8_t _00[offsetof(Effect, mapCollision)];
        struct AquaBlasterSprayData work;
    } aquaSpray;
    struct {
        uint8_t _00[offsetof(Effect, rotation.pitch)];
        struct AquaBlasterTrailData work;
    } aquaTrail;
    struct {
        uint8_t _00[offsetof(Effect, matrix.rotation)];
        ShiningLaserWork work;
    } shiningLaser;
} EffectValues;

#define EFFECT_DATA(effect) ((EffectValues *)(effect))

typedef union SceneObjectValues {
    SceneObject object;
    struct {
        uint8_t _00[offsetof(SceneObject, velocity.x)];
        uint32_t xy;
        union {
            uint32_t zAndTypeWork;
            struct {
                int16_t z;
                int16_t typeWorkWord;
            } parts;
        } tail;
    } velocity;
    struct {
        uint8_t _00[offsetof(SceneObject, rotation.pitch)];
        EntityFacing current;
        EntityFacing previous;
    } facing;
} SceneObjectValues;

#define SCENE_OBJECT_DATA(object) ((SceneObjectValues *)(object))

typedef union ModelValues {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        EntityFacing current;
        EntityFacing previous;
    } facing;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        SeraMissileGlowWork work;
    } glow;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        SeraParticleWork work;
    } seraParticles;
} ModelValues;

#define MODEL_DATA(model) ((ModelValues *)(model))

#define UNIT_PHASE_PAIR(unit) (((UnitStateWords *)(unit))->state.phasePair)

#endif
