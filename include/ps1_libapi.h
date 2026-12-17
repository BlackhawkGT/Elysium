#ifndef MML2_PS1_LIBAPI_H
#define MML2_PS1_LIBAPI_H

#define NREGS 40
#define R_GP 28
#define R_SR 35

#define HwCPU 0xF0000010u
#define HwCARD 0xF0000011u
#define SwCARD 0xF4000001u

#define EvSpIOE 0x0004
#define EvSpTIMOUT 0x0100
#define EvSpTRAP 0x1000
#define EvSpNEW 0x2000
#define EvSpERROR 0x8000

#define EvMdINTR 0x1000

#define FREAD 0x0001
#define FWRITE 0x0002
#define FCREAT 0x0200
#define FASYNC 0x8000

struct ToT {
    unsigned long *head;
    long size;
};

struct TCB {
    long status;
    long mode;
    unsigned long reg[NREGS];
    long system[6];
};

struct DIRENTRY {
    char name[20];
    long attr;
    long size;
    struct DIRENTRY *next;
    long head;
    char system[4];
};

long SetRCnt(unsigned long counter, unsigned short target, long mode);
long StartRCnt(unsigned long counter);
long StopRCnt(unsigned long counter);
long OpenEvent(unsigned long descriptor, long specifier, long mode, long (*function)());
long TestEvent(long event);
long EnableEvent(long event);
long DisableEvent(long event);
long OpenTh(long (*function)(), unsigned long stackPointer, unsigned long globalPointer);
int CloseTh(long thread);
int ChangeTh(long thread);
long Ps1Open(char *name, unsigned long mode);
long Ps1Close(long descriptor);
long Ps1Read(long descriptor, void *buffer, long size);
long Ps1Write(long descriptor, void *buffer, long size);
struct DIRENTRY *firstfile(char *name, struct DIRENTRY *result);
struct DIRENTRY *nextfile(struct DIRENTRY *result);
void FlushCache(void);
int EnterCriticalSection(void);
void ExitCriticalSection(void);
void InitCARD(long value);
long StartCARD(void);
void _bu_init(void);
long _card_info(long channel);
long _card_clear(long channel);
long _card_load(long channel);
long _card_format(long channel);

#endif
