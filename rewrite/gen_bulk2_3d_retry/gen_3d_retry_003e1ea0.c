/* GT PSP EBOOT 0x003e1ea0 - leaf helper */
#include "gen_bulk2_3d_retry.h"
#include "../include/gt_fpu.h"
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

void gen_3d_retry_003e1ea0(GenObj_3d_retry_arg2_70d363 *value, void *value2, GenObj_3d_retry_arg2_70d363 *value3)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  for (; value2 != ((void *) value); value = ((void *) value) + 0x28)
  {
    fvalue3 = value3->f_c;
    fvalue2 = value3->f_10;
    fvalue = GenBitsF32((u32) value3->f_8);
    fvalue5 = value3->f_14;
    fvalue4 = value3->f_18;
    fvalue6 = value3->f_1c;
    value->f_4 = value3->f_4;
    value->f_8 = gt_fpu_bits(fvalue);
    value->f_c = fvalue3;
    value->f_10 = fvalue2;
    value->f_14 = fvalue5;
    value->f_18 = fvalue4;
    value->f_1c = fvalue6;
    fvalue = value3->f_24;
    value->f_20 = value3->f_20;
    value->f_24 = fvalue;
  }

  return;
}
