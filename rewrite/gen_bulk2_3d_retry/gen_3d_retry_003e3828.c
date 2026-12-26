/* GT PSP EBOOT 0x003e3828 - leaf helper */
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

void gen_3d_retry_003e3828(GenObj_3d_retry_arg2_626013 *value, void *value2, GenObj_3d_retry_arg2_626013 *value3)
{
  u32 word;
  u32 word2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (value2 != ((void *) value))
  {
    word = value3->f_4;
    while (1)
    {
      word2 = value3->f_8;
      fvalue2 = value3->f_c;
      fvalue = value3->f_10;
      fvalue4 = value3->f_14;
      fvalue3 = value3->f_18;
      fvalue5 = value3->f_1c;
      value->f_4 = word;
      value->f_8 = word2;
      value->f_c = fvalue2;
      value->f_10 = fvalue;
      value->f_14 = fvalue4;
      value->f_18 = fvalue3;
      value->f_1c = fvalue5;
      gen_callee_ed155b_001f7570(((void *) value) + 0x20, ((void *) value3) + 0x20);
      gen_callee_ed155b_001f7570(((void *) value) + 0x30, ((void *) value3) + 0x30);
      if (value2 == (((void *) value) + 0x40))
        break;
      word = value3->f_4;
      value = ((void *) value) + 0x40;
    }

  }
  return;
}
