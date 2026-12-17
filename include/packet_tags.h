#ifndef MML2_PACKET_TAGS_H
#define MML2_PACKET_TAGS_H

#include "scalar_types.h"

#define PACKET_LINK(pointer) PacketPlace(pointer)
#define PACKET_AT(link) PacketAt(link)
#define PACKET_ADDRESS(p) PACKET_LINK(p)
#define PACKET_TAG(next, words) (PACKET_LINK(next) | ((words) << 24))
#define g_nextPacket (*(uint32_t **)FAST_MEMORY_POINTER(0x1F80004C))
#define g_nextEffectPacket (*(uint32_t **)FAST_MEMORY_POINTER(0x1F800050))

/* The ordering table uses the address word from this fast-memory cursor. */
typedef union PacketCursor {
    uint32_t *packet;
    uint32_t address;
} PacketCursor;

#define EFFECT_SPRITE_PALETTE_BITS 0x7c9100
#define GAS_CLOUD_PALETTE_BITS 0x7d1100

typedef struct {
    uint32_t tag, code, xy0, clut, xy1, wh;
} SpritePacket;

/* A view of a packet's first word (P_TAG in libgpu.h), with the next packet's address and the word count. */
typedef struct PacketLinkTag {
    uint32_t addr : 24;
    uint32_t len : 8;
} PacketLinkTag;

#define setaddr(p, address) (((PacketLinkTag *)(p))->addr = (uint32_t)(address))
#define getaddr(p) (uint32_t)(((PacketLinkTag *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, PACKET_LINK(p))
#define addPrims(ot, first, last) setaddr(last, getaddr(ot)), setaddr(ot, PACKET_LINK(first))

#endif
