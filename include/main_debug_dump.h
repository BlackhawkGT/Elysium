#ifndef MML2_MAIN_DEBUG_DUMP_H
#define MML2_MAIN_DEBUG_DUMP_H

#include "main_hardware.h"

extern char g_debugDumpWordFormat[];
extern char g_exceptionWordFormat[];
extern char g_debugDumpHalfwordFormat[];
extern char g_debugDumpByteFormat[];

void PrintDebugText(uint32_t position, const char *format, ...);
void PrintDebugMemoryDump(void *address, uint32_t width);

#endif
