#pragma once
/* The versions the language settings pick, 1 for the US version and 0 for the Japanese one */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* The text's version */
extern uint8_t g_englishVersion;
/* The voices' version, which the staff roll's pictures follow, since they come with its song */
extern uint8_t g_englishVoices;
#ifdef __cplusplus
}
#endif
