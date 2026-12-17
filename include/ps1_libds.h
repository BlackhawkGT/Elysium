#ifndef MML2_PS1_LIBDS_H
#define MML2_PS1_LIBDS_H

#include "scalar_types.h"

#define DslCdromFormat 0x04
#define DslSetloc 0x02
#define DslSetmode 0x0E
#define DslComplete 0x02
#define DslDataReady 0x01
#define DslDiskError 0x05
#define DslReadN 0x06
#define DslStop 0x08
#define DslPause 0x09
#define DslSetfilter 0x0D
#define DslGetlocP 0x11
#define DslSeekL 0x15
#define DslReadS 0x1B
#define DslStatShellOpen 0x10

typedef struct DslLOC {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} DslLOC;

typedef struct DslFILE {
    DslLOC pos;
    unsigned long size;
    char name[16];
} DslFILE;

typedef struct DslATV {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
} DslATV;

typedef void (*DslCB)(unsigned char interrupt, unsigned char *result);
typedef void (*DslRCB)(unsigned char interrupt, unsigned char *result, unsigned long *sector);

int DsInit(void);
int DsCommand(unsigned char command, unsigned char *parameters, DslCB callback, int count);
int DsPacket(unsigned char mode, DslLOC *position, unsigned char command, DslCB callback, int count);
int DsSync(int id, unsigned char *result);
void DsFlush(void);
int DsSystemStatus(void);
unsigned char DsStatus(void);
int DsMix(DslATV *volume);
int DsGetSector(void *destination, int count);
DslLOC *DsIntToPos(int sector, DslLOC *position);
int DsStartReadySystem(DslRCB callback, int count);
void DsEndReadySystem(void);
int DsReadySystemMode(int mode);
int DsControl(unsigned char command, unsigned char *parameters, unsigned char *result);
int DsControlB(unsigned char command, unsigned char *parameters, unsigned char *result);
DslFILE *DsSearchFile(DslFILE *file, char *name);
int DsGetDiskType(void);

#endif
