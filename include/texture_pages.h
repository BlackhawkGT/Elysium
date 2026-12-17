#ifndef MML2_TEXTURE_PAGES_H
#define MML2_TEXTURE_PAGES_H

/* Video memory (448, 0). SUBSCN.BIN's pictures are loaded here while the sub screen is open; stages keep their own
   textures here the rest of the time. */
#define SUB_SCREEN_TEXTURE_PAGE 7
/* Video memory (832, 0). GAME.BIN's pictures: item icons, gauges, scroll bars, the message arrow and the weapon stat
   bars. The title and select screens load SELECT.BIN's picture here instead. */
#define INTERFACE_TEXTURE_PAGE 13

#endif
