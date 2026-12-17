#ifndef MML2_MODEL_RESOURCE_VIEWS_H
#define MML2_MODEL_RESOURCE_VIEWS_H

#include "entity.h"
#include "model_resource.h"

typedef union ActorModelAttachData {
    Actor object;
    struct {
        uint8_t _00[offsetof(Actor, partCount)];
        uint32_t word;
    } counts;
    struct {
        uint8_t _00[offsetof(Actor, axisScale)];
        uint32_t word;
    } appearance;
} ActorModelAttachData;

typedef union ModelAttachData {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, axisScale)];
        uint32_t word;
    } appearance;
} ModelAttachData;

typedef union ModelResourceDescriptorData {
    ModelResourceDescriptor object;
    uint32_t counts;
    struct {
        uint8_t _00[0x2C];
        uint16_t medium;
        uint16_t low;
    } distanceBits;
} ModelResourceDescriptorData;

#endif
