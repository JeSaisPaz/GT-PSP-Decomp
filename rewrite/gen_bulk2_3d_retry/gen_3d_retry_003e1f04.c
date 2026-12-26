/* GT PSP EBOOT 0x003e1f04 - leaf helper */
#include "gen_bulk2_3d_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_3d_retry_003e1f04(GenObj_3d_retry_arg2_cafcb8 *value, void *value2, GenObj_3d_retry_arg2_cafcb8 *value3)
{
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  for (; value2 != ((void *) value); value = ((void *) value) + 0x30)
  {
    fvalue2 = value3->f_c;
    fvalue = value3->f_10;
    word = value3->f_8;
    fvalue4 = value3->f_14;
    fvalue3 = value3->f_18;
    fvalue5 = value3->f_1c;
    value->f_4 = value3->f_4;
    value->f_8 = word;
    value->f_c = fvalue2;
    value->f_10 = fvalue;
    value->f_14 = fvalue4;
    value->f_18 = fvalue3;
    value->f_1c = fvalue5;
    value->f_20 = value3->f_20;
    value->f_24 = value3->f_24;
    value->f_28 = value3->f_28;
    value->f_2c = value3->f_2c;
  }

  return;
}
