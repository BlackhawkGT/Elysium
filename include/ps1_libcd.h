#ifndef MML2_PS1_LIBCD_H
#define MML2_PS1_LIBCD_H

#include "ps1_libds.h"

typedef DslLOC CdlLOC;

int CdPosToInt(CdlLOC *position);
CdlLOC *CdIntToPos(int sector, CdlLOC *position);

#endif
