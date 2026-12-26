/* GT PSP EBOOT 0x003e25e0 - leaf helper */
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

u32 *gen_3d_retry_003e25e0(GenObj_3d_retry_arg0_73d2ac *value, void *value2, GenObj_3d_retry_arg2_247794 *object3)
{
  u32 word;
  u32 *handle;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  handle = (void *) object3;
  if (((void *) value) != value2)
  {
    do
    {
      if (handle != 0)
      {
        word3 = value->f_c;
        word2 = value->f_10;
        word = value->f_8;
        word5 = value->f_14;
        word4 = value->f_18;
        word6 = value->f_1c;
        object3->f_4 = value->f_4;
        object3->f_8 = word;
        object3->f_c = GenBitsF32((u32) word3);
        object3->f_10 = GenBitsF32((u32) word2);
        object3->f_14 = GenBitsF32((u32) word5);
        object3->f_18 = GenBitsF32((u32) word4);
        object3->f_1c = GenBitsF32((u32) word6);
        GT_STORE_P(object3->f_0 , gen_tbl_004c9e00);
        object3->f_20 = GenBitsF32((u32) value->f_20);
        object3->f_24 = GenBitsF32((u32) value->f_24);
        object3->f_28 = GenBitsF32((u32) value->f_28);
        object3->f_2c = GenBitsF32((u32) value->f_2c);
      }
      value = ((void *) value) + 0x30;
      handle = handle + 12;
      object3 = ((void *) object3) + 0x30;
    }
    while (((void *) value) != value2);
  }
  return handle;
}
