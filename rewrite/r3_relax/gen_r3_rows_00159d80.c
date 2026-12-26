/* GT PSP EBOOT 0x00159d80 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r3_rows_00159d80(float fvalue, GenObj_r3_rows_arg1_2d2169 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenObj_r3_rows_00159d80_tmp *entry;
  void *handle;
  s32 num_a;
  s32 num_b;
  s32 dist;
  float *handle3;
  void *cursor;
  u32 offset;
  u32 state;
  float fvalue2;
  offset = 0;
  entry = GT_LOAD_P(GenObj_r3_rows_00159d80_tmp, value2->f_c);
  cursor = ((void *) entry) + 0x270;
  if (0.0f <= fvalue)
  {
    handle = gen_callee_0013ab40(cursor);
    offset = 1;
    if (handle == 0)
    {
      handle = gen_callee_00157ba4(cursor);
      if (handle == 0)
      {
        state = (u32) entry->f_280;
        offset = 1;
        if (((s32) state) < 2)
        {
          return state;
        }
        do
        {
          handle3 = (cursor + (offset * 4)) + 0x80;
          num_a = 2000;
          dist = 0x5dc;
          do
          {
            num_b = num_a;
            if (value3 != '\0')
            {
              num_b = dist;
            }
            dist = gen_callee_00159d1c(value2, offset);
            fvalue2 = *handle3;
            num_a = 500;
            handle3 = ((void *) handle3) + 4;
            if (fvalue < gt_fpu_div(gt_fpu_mul(gt_fpu_cvt_s_w((s32) (dist - num_b)), 0.10471976f), fvalue2))
            {
              return offset;
            }
            offset = offset + 1;
            if (((s32) state) <= ((s32) offset))
            {
              return state;
            }
            dist = 0;
          }
          while (offset != 1);
        }
        while (1);
      }
      offset = 1;
    }
  }
  return offset;
}


