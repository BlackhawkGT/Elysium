#ifndef MML2_MODEL_ANIMATION_H
#define MML2_MODEL_ANIMATION_H

#include "pose.h"

#include "scalar_types.h"

#define g_modelData (*(uint8_t **)FAST_MEMORY_POINTER(0x1F800074))
#define g_packedModelPose ((uint32_t *)FAST_MEMORY(0x1F800144))
#define g_animationAlignmentTrap (*(uint32_t *)(uintptr_t)0x84555555)

#define g_packedPose ((uint32_t *)FAST_MEMORY(0x1F800124))

#define g_packedSecondaryPose ((uint32_t *)FAST_MEMORY(0x1F800188))

#define g_playerAnimations ((uint8_t *)FILE_MEMORY(0x80110800))

#define g_playerPoseStarts ((uint32_t *)FILE_MEMORY(0x80113A00))

#define g_playerPoseStarts60 ((uint32_t *)FILE_MEMORY(0x80121E20))

#define g_playerPoseStarts70 ((uint32_t *)FILE_MEMORY(0x80121400))

#define g_playerSequenceStarts ((uint32_t *)FILE_MEMORY(0x80123000))
#define g_playerSequenceStarts60 ((uint32_t *)FILE_MEMORY(0x801246B0))
#define g_playerSequenceStarts70 ((uint32_t *)FILE_MEMORY(0x80124600))

#endif
