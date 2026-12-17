#include "ps1_libds.h"
#include "main_disc_files.h"

#if MML2_REGION_US
char g_discExecutableNames[2][16] = { "\\SLUS_011.40;1", "\\SLUS_011.40;1" };
#else
char g_discExecutableNames[2][16] = { "\\SLPS_027.11;1", "\\SLPS_027.11;1" };
#endif

/* 0x8001C08C */
int CheckMainDiscFiles(void)
{
    DslFILE file;
    int result;

    if (DsSearchFile(&file, g_discExecutableNames[0]) == 0) {
        g_discFileTableIndex = 0;
        result = 0;
    } else if (DsSearchFile(&file, g_discExecutableNames[1]) != 0) {
        g_discFileTableIndex = 0xFF;
        result = -1;
    } else {
        g_discFileTableIndex = 1;
        result = 1;
    }
    return result;
}

/* 0x8001C000 */
int CheckMainDisc(void)
{
    DslFILE file;
    g_discRequestFlags &= ~(MAIN_DISC_WRONG_FORMAT | MAIN_DISC_EXECUTABLE_MISSING);
    if (DsGetDiskType() != DslCdromFormat) {
        g_discRequestFlags |= MAIN_DISC_WRONG_FORMAT;
        return -1;
    } else if (DsSearchFile(&file, g_discExecutableNames[g_expectedDiscFileTableIndex]) == 0) {
        g_discRequestFlags |= MAIN_DISC_EXECUTABLE_MISSING;
        return -1;
    }
    return 0;
}
