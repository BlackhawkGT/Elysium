#ifndef MML2_AREA_MARKER_LISTS_H
#define MML2_AREA_MARKER_LISTS_H

#include "scalar_types.h"

extern uint8_t *g_lavaSmokeMapPieceLists[4];
extern uint8_t *g_saulKadaRuinsBLavaSmokeMapPieceLists[4];
extern uint8_t g_lavaSmokeMapPieces1[];
extern uint8_t g_saulKadaRuinsCLavaSmokeMapPieces1[];

struct SmallEntity;
struct MapPiece;
signed char MatchListedMapPieceSide(struct SmallEntity *entity, struct MapPiece *piece);
signed char MatchListedMapPieceSide_SaulKadaRuinsB(struct SmallEntity *entity, struct MapPiece *piece);
signed char MatchListedMapPieceSide_SaulKadaRuins(void *unused, struct MapPiece *piece);

#endif
