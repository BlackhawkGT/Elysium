#ifndef MML2_RENDER_FUNCTIONS_H
#define MML2_RENDER_FUNCTIONS_H

#include "ps1_libgte.h"
#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "scalar_types.h"

void DrawEffectPackets(void);

void InitGpuRectPacket(void *packet, const unsigned int *rectangle);
void LinkOrderingTablePrimitive(unsigned int *orderingTable, unsigned int *packet);

void DrawScreenWipeStyle5(void);

#endif
