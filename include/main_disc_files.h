#ifndef MML2_MAIN_DISC_FILES_H
#define MML2_MAIN_DISC_FILES_H

#include "libds.h"
#include "main_disc.h"

extern char g_discExecutableNames[2][16];
#define g_expectedDiscFileTableIndex (g_discFileTableSelection.bytes.expectedFileTable)

int CheckMainDisc(void);
int CheckMainDiscFiles(void);

#endif
