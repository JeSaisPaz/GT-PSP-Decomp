/* GT PSP EBOOT 0x0027ab58 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027ab58(u32 value, u32 value2, s32 value3, GenObj_26_c_arg3_b5a5eb *value4)
{
  GenFrame_0027ab58 frame;
  s32 word;
  GenObj_26_c_0027ab58_ptr *entry;
  (void) value;
  if (value3 == 2)
  {
    gen_callee2_002783a4(frame.f_2c, value4);
    gen_callee3_002783a4(&frame.f_30, value2);
    if (frame.f_30 == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_0027ab58_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_0027ab58_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad350);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_0027ab58_1, GT_LOAD_P(GenVt_0027ab58_ptr, entry->f_0)->f_5c)(frame.f_34, entry);
    gen_callee_0027a99c(frame.f_30, frame.f_2c, frame.f_34, gen_arrs32_004f2fdc);
    gen_callee_00265d68(frame.f_34);
    gen_callee_002579ec(&frame.f_30);
    gen_callee2_002579ec(frame.f_2c);
  }
  else
    if (value3 == 3)
  {
    gen_callee2_002783a4(frame.f_2c, value4);
    gen_callee3_002783a4(&frame.f_38, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_0027ab58_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_0027ab58_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad350);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_0027ab58_1, GT_LOAD_P(GenVt_0027ab58_ptr, entry->f_0)->f_5c)(frame.f_3c, entry);
    entry = GT_LOAD_P(GenObj_26_c_0027ab58_ptr, value4->f_8);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad350);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_0027ab58_1, GT_LOAD_P(GenVt_0027ab58_ptr, entry->f_0)->f_5c)(frame.f_40, entry);
    gen_callee2_0027a99c(frame.f_38, frame.f_2c, frame.f_3c, frame.f_40);
    gen_callee_00265d68(frame.f_40);
    gen_callee_00265d68(frame.f_3c);
    gen_callee_002579ec(&frame.f_38);
    gen_callee2_002579ec(frame.f_2c);
  }
  return;
}
