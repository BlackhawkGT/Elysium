#ifndef MML2_MODEL_MATRIX_WORK_H
#define MML2_MODEL_MATRIX_WORK_H

#include "geometry_types.h"
#include "struct_copies.h"

#define g_modelViewMatrix (*(MATRIX *)FAST_MEMORY(0x1F8000C0))
/* Identity rotation and zero translation, stored as eight words. */
#define g_identityMatrix (*(MatrixCopy *)FAST_MEMORY(0x1F800100))

#endif
