// SPDX-License-Identifier: 0BSD
#include "sjislit.h"

const char exsample1[] = SJISLIT_STR(こ, ん, に, ち, は, 世, 界);
const char exsample2[] = "Hello," SJISLIT_STR(世, 界);
const char exsample3[] = SJISLIT_STR(改) "\x0D""\x0A" SJISLIT_STR(行);
const unsigned int exsample4 = SJISLIT_CHR(こ);