#pragma once
/* The sound parts of the files the game loads (sound_loading.c) */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Each file read starts the held-back banks and music over, as the PS1's ReadDiscFileSectors does */
void BeginSoundFileRead(void);
/* A part of kind 5 (a sound bank), 8 or 9 (music, stored or compressed), 14 (a bank held back) or 15 or 16 (music
   held back), with its 48-byte header and its contents unpacked */
void LoadSoundPart(uint32_t type, const uint8_t *header, const uint8_t *data, uint32_t size);
/* The place a sound bank part (kind 5 or 14) goes to */
unsigned SoundBankPlace(const uint8_t *header);
/* A sound bank part of a file loaded before, from the other version's disc. It goes in unless its place now holds a
   bank with another tag, or the same bytes. */
void ReloadSoundBank(const uint8_t *header, const uint8_t *data);
#ifdef __cplusplus
}
#endif
