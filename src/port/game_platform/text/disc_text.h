#pragma once
/* The game's text tables that its files carry on the disc (disc_text.c), filled from the disc of the text's language.
   A table that several stage files carry is read from the first. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A table's file in one version (0 for the program file), where it puts the table in the PS1's memory, and its size */
typedef struct DiscTextPlace {
    const char *file;
    uint32_t address;
    uint32_t size;
} DiscTextPlace;

typedef struct DiscText {
    void *table;
    uint32_t room;
    DiscTextPlace us;
    DiscTextPlace japanese;
} DiscText;

extern const DiscText g_discTexts[];
extern const int g_discTextCount;

#ifdef __cplusplus
}
#endif
