/* GT PSP EBOOT 0x00041ba8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_mgamecondition_00041ba8(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_264e72 *object4)
{
  GenFrame_00041ba8 frame;
  void *handle;
  u32 *handle2;
  u32 result;
  s32 word;
  GenObj_front_04_00041ba8_ptr2 *entry;
  (void) value2;
  if (value3 == 0)
  {
    gen_callee_745773_000418d0(frame.f_18, gt_ptr_from_u32(value2));
    if (frame.f_18[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_01e60e_00041798(frame.f_18[0]);
    gen_callee_5725f3_002579ec(frame.f_18);
    handle2 = gen_callee_746079_000900e4(handle);
    gen_callee_be5e01_00281b1c(&frame.f_1c, *handle2);
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    return gt_ptr_from_u32(gen_callee_3403e7_002579ec(&frame.f_1c));
  }
  else
  {
    gen_callee_745773_000418d0(&frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_427d09_00041798(frame.f_20);
    gen_callee_5725f3_002579ec(&frame.f_20);
    entry = GT_LOAD_P(GenObj_front_04_00041ba8_ptr2, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a54);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_00041ba8_1, GT_LOAD_P(GenVt_00041ba8_ptr2, entry->f_0)->f_3c)(entry);
    return gen_callee_077fbe_000900f4(handle, result);
  }
}
