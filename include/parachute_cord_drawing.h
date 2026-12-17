#ifndef MML2_PARACHUTE_CORD_DRAWING_H
#define MML2_PARACHUTE_CORD_DRAWING_H

#include "entity.h"
#include "game_globals.h"
#include "libgte.h"
#include "packet_tags.h"

struct ParachuteCordData;

void DrawParachuteCord(Unit *self, struct ParachuteCordData *cord);

#endif
