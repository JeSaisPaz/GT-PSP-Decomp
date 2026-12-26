/* GT PSP EBOOT 0x003e24bc - leaf helper */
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

u32 *gen_3d_retry_003e24bc(GenObj_3d_retry_arg0_cafcb8 *value, void *value2, GenObj_3d_retry_arg2_247794 *object3)
{
  u32 word;
  void *handle;
  u32 *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  handle2 = (void *) object3;
  if (((void *) value) != value2)
  {
    do
    {
      handle = ((void *) value) + 0x30;
      if (handle2 != 0)
      {
        fvalue2 = value->f_c;
        fvalue = value->f_10;
        word = value->f_8;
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
        GT_STORE_P(object3->f_0 , gen_tbl_004c9e00);
        object3->f_20 = value->f_20;
        object3->f_24 = value->f_24;
        object3->f_28 = value->f_28;
        object3->f_2c = value->f_2c;
      }
      handle2 = handle2 + 12;
      object3 = ((void *) object3) + 0x30;
      value = handle;
    }
    while (((void *) handle) != value2);
  }
  return handle2;
}
