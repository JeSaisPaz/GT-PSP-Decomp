/* GT PSP EBOOT 0x003e38e8 - leaf helper */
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

void gen_3d_retry_003e38e8(GenObj_3d_retry_arg0_cd4c71 *object, s32 value2, GenObj_3d_retry_arg2_afed93 *value3)
{
  u32 word;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        word = value3->f_8;
        fvalue2 = value3->f_c;
        fvalue = value3->f_10;
        fvalue4 = value3->f_14;
        fvalue3 = value3->f_18;
        fvalue5 = value3->f_1c;
        object->f_4 = value3->f_4;
        object->f_8 = word;
        object->f_c = fvalue2;
        object->f_10 = fvalue;
        object->f_14 = fvalue4;
        object->f_18 = fvalue3;
        object->f_1c = fvalue5;
        GT_STORE_P(object->f_0 , gen_tbl_004cbf88);
        gen_callee_463532_0016018c(((void *) object) + 0x20, ((void *) value3) + 0x20);
        object->f_30 = value3->f_30;
        gen_callee_463532_0016018c(((void *) object) + 0x40, ((void *) value3) + 0x40);
        object->f_50 = value3->f_50;
      }
      object = ((void *) object) + 0x60;
    }
    while (value2 != offset);
  }
  return;
}
