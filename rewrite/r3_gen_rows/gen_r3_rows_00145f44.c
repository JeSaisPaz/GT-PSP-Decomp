/* GT PSP EBOOT 0x00145f44 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00145f44(GenObj_r3_rows_arg0_a2f4ce *value)
{
  u8 word;
  s32 state;
  s32 state2;
  GenObj_r3_rows_00145f44_tmp3 *entry;
  entry = GT_LOAD_P(GenObj_r3_rows_00145f44_tmp3, value->f_8);
  state = gen_callee_0015a3f4(value);
  if (state == (-1))
  {
    return;
  }
  if (((u8) entry->f_5f9) != '\0')
  {
    if ((state == 0) || (entry->f_5f8 == '\0'))
    {
      entry->f_5f9_u8 = 2;
    }
    else
    {
      state2 = gen_callee_00157bb4(gt_ptr_from_u32(value->f_c + 0x270));
      if (state2 == 0)
      {
        entry->f_5f9_u8 = 3;
        word = entry->f_5f8_u8;
      }
      else
      {
        word = entry->f_5f8_u8;
      }
      if (((s32) ((u32) word)) < state)
      {
        entry->f_74f = 1;
      }
      else
        if (state < ((s32) ((u32) word)))
      {
        entry->f_74f = 0xff;
      }
    }
  }
  gen_callee_00159cac(value, state);
  return;
}
