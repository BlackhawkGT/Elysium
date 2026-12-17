#include "message_window.h"
#include "scalar_types.h"

/* 0x8004829C */
uint32_t SkipThreeTextBytes(MessageWindow *window)
{
    window->script += 3;
    return MSG_STEP_NEXT;
}

/* 0x8004826C */
uint32_t SkipOneTextByte(MessageWindow *window)
{
    window->script++;
    return MSG_STEP_NEXT;
}

/* 0x80048284 */
uint32_t SkipTwoTextBytes(MessageWindow *window)
{
    window->script += 2;
    return MSG_STEP_NEXT;
}

/* 0x800482B4 */
uint32_t SkipFourTextBytes(MessageWindow *window)
{
    window->script += 4;
    return MSG_STEP_NEXT;
}

/* 0x800482CC */
uint32_t SkipFiveTextBytes(MessageWindow *window)
{
    window->script += 5;
    return MSG_STEP_NEXT;
}

/* 0x800482E4 */
uint32_t SkipSixTextBytes(MessageWindow *window)
{
    window->script += 6;
    return MSG_STEP_NEXT;
}

/* 0x800482FC */
uint32_t SkipSevenTextBytes(MessageWindow *window)
{
    window->script += 7;
    return MSG_STEP_NEXT;
}

/* 0x80048314 */
uint32_t SkipEightTextBytes(MessageWindow *window)
{
    window->script += 8;
    return MSG_STEP_NEXT;
}

/* 0x8004832C */
uint32_t SkipNineTextBytes(MessageWindow *window)
{
    window->script += 9;
    return MSG_STEP_NEXT;
}

/* 0x80048344 */
void SkipOneByteWhenDrawing(MessageWindow *window)
{
    window->render++;
}

/* 0x8004836C */
void SkipThreeBytesWhenDrawing(MessageWindow *window)
{
    window->render += 3;
}

/* 0x8004E044 */
void SkipThreeBytesWhenDrawing2(MessageWindow *window)
{
    window->render += 3;
}

/* 0x80048380 */
void SkipFourBytesWhenDrawing(MessageWindow *window)
{
    window->render += 4;
}

/* 0x80048394 */
void SkipFiveBytesWhenDrawing(MessageWindow *window)
{
    window->render += 5;
}

/* 0x800483A8 */
void SkipSixBytesWhenDrawing(MessageWindow *window)
{
    window->render += 6;
}

/* 0x800483BC */
void SkipSevenBytesWhenDrawing(MessageWindow *window)
{
    window->render += 7;
}

/* 0x800483D0 */
void SkipEightBytesWhenDrawing(MessageWindow *window)
{
    window->render += 8;
}

/* 0x800483E4 */
void SkipNineBytesWhenDrawing(MessageWindow *window)
{
    window->render += 9;
}

/* 0x800483F8 */
void SkipThirteenBytesWhenDrawing(MessageWindow *window)
{
    window->render += 13;
}

/* 0x8004840C */
void SkipFourteenBytesWhenDrawing(MessageWindow *window)
{
    window->render += 14;
}

/* 0x8004CCC0 */
void SkipBranchListWhenDrawing(MessageWindow *window)
{
    uint8_t *render = window->render;
    unsigned int count;
    window->render = render + 2;
    count = render[2];
    render += 3;
    window->render = render + count;
}

/* 0x8004CDE4 */
void SkipBoxListWhenDrawing(MessageWindow *window)
{
    uint8_t *render = window->render;
    unsigned int count;
    window->render = render + 3;
    count = render[3];
    render += 4;
    window->render = render + count;
}

/* 0x8004E42C */
void SkipBoxListWhenDrawing2(MessageWindow *window)
{
    uint8_t *render = window->render;
    unsigned int count;
    window->render = render + 3;
    count = render[3];
    render += 4;
    window->render = render + count;
}

/* 0x8004EB18 */
void SkipChoiceFlagsWhenDrawing(MessageWindow *window)
{
    uint8_t *render = window->render;
    unsigned int count;
    window->render = render + 2;
    count = render[2];
    render += 3;
    window->render = render + count * 2;
}
