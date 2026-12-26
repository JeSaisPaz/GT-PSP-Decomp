/* GT PSP EBOOT 0x003e39e4 - leaf helper */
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

GenObj_3d_retry_arg2_cd4c71 *gen_3d_retry_003e39e4(GenObj_3d_retry_arg0_afed93 *value, void *value2, GenObj_3d_retry_arg2_cd4c71 *object3)
{
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (((void *) value) != value2)
  {
    do
    {
      if (object3 != 0)
      {
        word = value->f_8;
        fvalue2 = value->f_c;
        fvalue = value->f_10;
        fvalue4 = value->f_14;
        fvalue3 = value->f_18;
        fvalue5 = value->f_1c;
        object3->f_4 = value->f_4;
        object3->f_8 = word;
        object3->f_c = fvalue2;
        object3->f_10 = fvalue;
        object3->f_14 = fvalue4;
        object3->f_18 = fvalue3;
        object3->f_1c = fvalue5;
        GT_STORE_P(object3->f_0 , gen_tbl_004cbf88);
        gen_callee_463532_0016018c(((void *) object3) + 0x20, ((void *) value) + 0x20);
        object3->f_30 = value->f_30;
        gen_callee_463532_0016018c(((void *) object3) + 0x40, ((void *) value) + 0x40);
        object3->f_50 = value->f_50;
      }
      value = ((void *) value) + 0x60;
      object3 = ((void *) object3) + 0x60;
    }
    while (((void *) value) != value2);
  }
  return object3;
}
