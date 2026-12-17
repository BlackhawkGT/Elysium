/* Model meshes are the lists of polygons the mesh drawers walk (DrawMesh, DrawMeshWithFog, EmitPlayerModelGeometry).
   Each polygon is 12 bytes, with triangles first, then quads. */
#ifndef MML2_MESH_H
#define MML2_MESH_H

#include "pose.h"

#include "libgte.h"

/* The corners' texture coordinates, then the corner vertex indices (7 bits each), the texture number (bits 28-29),
   "draw a little nearer" (bit 30) and "no vertex colors" (bit 31). Triangles leave uv[3] unused. */
typedef struct MeshPolygon {
    uint16_t uv[4];
    uint32_t info;
} MeshPolygon;

#define MESH_POLYGON_NEARER 0x40000000
#define MESH_POLYGON_NO_VERTEX_COLORS 0x80000000

/* Bits of the mesh drawing flags. */
#define MODEL_DRAW_TINTED 0x2
#define MODEL_DRAW_SHARED_VERTICES 0x4
#define MODEL_DRAW_FOG_LEVEL 0x70000
#define MODEL_DRAW_BLEND_MODE 0x600000
#define MODEL_DRAW_SEMI_TRANSPARENT 0x2000000
#define MODEL_DRAW_VERTEX_COLORS 0x80000000

/* Fast memory for the mesh drawers. It holds the corners being unpacked, their screen positions, their depths and, with
   fog, the corner colors. */
#define g_meshVertexInput ((SVECTOR *)FAST_MEMORY(0x1F8000E8))
#define g_meshScreenXY ((uint32_t *)FAST_MEMORY(0x1F800100))
#define g_meshDepths ((uint16_t *)FAST_MEMORY(0x1F800300))
#define g_meshFogColors ((uint32_t *)FAST_MEMORY(0x1F8000C0))

#endif
