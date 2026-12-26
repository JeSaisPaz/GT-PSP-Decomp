/* GT PSP EBOOT 0x003e2bd4 - leaf helper */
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

GenObj_3d_retry_arg2_6d9f5e *gen_3d_retry_003e2bd4(GenObj_3d_retry_arg0_70d363 *value, void *value2, GenObj_3d_retry_arg2_6d9f5e *object3)
{
  float fvalue;
  void *handle;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if (((void *) value) != value2)
  {
    do
    {
      handle = ((void *) value) + 0x28;
      if (object3 != 0)
      {
        fvalue3 = value->f_c;
        fvalue2 = value->f_10;
        fvalue = GenBitsF32((u32) value->f_8);
        fvalue5 = value->f_14;
        fvalue4 = value->f_18;
        fvalue6 = value->f_1c;
        object3->f_4 = value->f_4;
        object3->f_8 = gt_fpu_bits(fvalue);
        object3->f_c = fvalue3;
        object3->f_10 = fvalue2;
        object3->f_14 = fvalue5;
        object3->f_18 = fvalue4;
        object3->f_1c = fvalue6;
        fvalue = value->f_24;
        fvalue2 = value->f_20;
        GT_STORE_P(object3->f_0 , gen_tbl_004ca6e0);
        object3->f_20 = fvalue2;
        object3->f_24 = fvalue;
      }
      object3 = ((void *) object3) + 0x28;
      value = handle;
    }
    while (((void *) handle) != value2);
  }
  return object3;
}
