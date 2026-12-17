#ifndef MML2_SHOP_PRICE_TEXT_H
#define MML2_SHOP_PRICE_TEXT_H

#include "scalar_types.h"

/* A message script line holding one price. */
typedef union ShopRowText {
    uint8_t script[12];
    struct {
        uint16_t lineOffset;
        signed char digits[7];
        uint8_t _09[3];
    } line;
} ShopRowText;

extern ShopRowText g_shopPriceTexts[7];

#endif
