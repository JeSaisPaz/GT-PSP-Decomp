/* GT PSP EBOOT 0x003e242c - leaf helper */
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

u32 *gen_3d_retry_003e242c(u8 *value, void *value2, GenObj_3d_retry_arg2_247794 *object3)
{
  u32 word;
  u32 *cursor;
  u32 *handle;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  handle = (void *) object3;
  if (((void *) value) != value2)
  {
    cursor = (void *) (value + 0x2c);
    do
    {
      value = value + 0x30;
      if (handle != 0)
      {
        word3 = cursor[-8];
        word2 = cursor[-7];
        word = cursor[-9];
        word5 = cursor[-6];
        word4 = cursor[-5];
        word6 = cursor[-4];
        object3->f_4 = cursor[-10];
        object3->f_8 = word;
        object3->f_c = GenBitsF32((u32) word3);
        object3->f_10 = GenBitsF32((u32) word2);
        object3->f_14 = GenBitsF32((u32) word5);
        object3->f_18 = GenBitsF32((u32) word4);
        object3->f_1c = GenBitsF32((u32) word6);
        GT_STORE_P(object3->f_0 , gen_tbl_004c9e00);
        object3->f_20 = GenBitsF32((u32) cursor[-3]);
        object3->f_24 = GenBitsF32((u32) cursor[-2]);
        object3->f_28 = GenBitsF32((u32) cursor[-1]);
        object3->f_2c = gt_fpu_from_bits(*cursor);
      }
      cursor = cursor + 12;
      handle = handle + 12;
      object3 = ((void *) object3) + 0x30;
    }
    while (value2 != ((void *) value));
  }
  return handle;
}
