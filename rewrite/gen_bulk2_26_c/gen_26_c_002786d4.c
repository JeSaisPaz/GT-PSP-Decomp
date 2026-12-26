/* GT PSP EBOOT 0x002786d4 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_002786d4(u32 value, u32 value2, s32 value3, GenObj_26_c_arg3_baf9f3 *object4)
{
  GenFrame_002786d4 frame;
  s32 word;
  GenObj_26_c_002786d4_ptr *entry;
  (void) value;
  (void) value2;
  gen_callee_002783a4(frame.f_30, gt_ptr_from_u32(value2));
  if (value3 == 1)
  {
    if (frame.f_30[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_002786d4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_002786d4_ptr, object4->f_0);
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
    GT_LOAD_FN(GenVfn_002786d4_1, GT_LOAD_P(GenVt_002786d4_ptr, entry->f_0)->f_5c)(frame.f_34, entry);
    gen_callee2_00272aa0(frame.f_38);
    gen_callee_0041c45c(frame.f_30[0], frame.f_34, frame.f_38);
    gen_callee2_002579ec(frame.f_38);
    gen_callee_00265d68(frame.f_34);
  }
  else
    if (value3 == 2)
  {
    if (frame.f_30[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_002786d4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_002786d4_ptr, object4->f_0);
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
    GT_LOAD_FN(GenVfn_002786d4_1, GT_LOAD_P(GenVt_002786d4_ptr, entry->f_0)->f_5c)(frame.f_3c, entry);
    gen_callee2_00257a78(frame.f_40, ((void *) object4) + 4);
    gen_callee_0041c45c(frame.f_30[0], frame.f_3c, frame.f_40);
    gen_callee2_002579ec(frame.f_40);
    gen_callee_00265d68(frame.f_3c);
  }
  return gen_callee_002579ec(frame.f_30);
}
