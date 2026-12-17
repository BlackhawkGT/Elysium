#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"

/* 0x801077DC */
FaceStep g_saulKadaRuinsEvent43PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x801077E0 */
FaceStep g_saulKadaRuinsEvent43PlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x801077EC */
FaceStep g_saulKadaRuinsEvent43PlayerEyeAnimation2[] = {
    FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW(30, 10), FACE_SHOW(31, 3),      FACE_SHOW(24, 3),
    FACE_SHOW(23, 3), FACE_SHOW(31, 3), FACE_SHOW(24, 3),  FACE_SHOW_STOP(23, 3),
};

/* 0x80107810 */
FaceAnimation g_saulKadaRuinsEvent43PlayerEyeAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent43PlayerEyeAnimation0,
    /* 1 */ g_saulKadaRuinsEvent43PlayerEyeAnimation1,
    /* 2 */ g_saulKadaRuinsEvent43PlayerEyeAnimation2,
};

/* 0x8010781C */
FaceStep g_saulKadaRuinsEvent43PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80107820 */
FaceStep g_saulKadaRuinsEvent43PlayerMouthAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x8010782C */
FaceStep g_saulKadaRuinsEvent43PlayerMouthAnimation2[] = {
    FACE_SHOW(28, 16),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x80107838 */
FaceAnimation g_saulKadaRuinsEvent43PlayerMouthAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent43PlayerMouthAnimation0,
    /* 1 */ g_saulKadaRuinsEvent43PlayerMouthAnimation1,
    /* 2 */ g_saulKadaRuinsEvent43PlayerMouthAnimation2,
};
