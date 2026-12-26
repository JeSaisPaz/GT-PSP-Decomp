/* GT PSP EBOOT 0x0004e69c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_0004e69c(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_874adb *object4)
{
  GenFrame_0004e69c frame;
  u8 result;
  void *handle;
  GenObj_front_04_0004e69c_tmp2 *entry;
  GenObj_front_04_0004e69c_ptr *entry2;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_cc26a2_000507c4(&frame.f_1c, gt_ptr_from_u32(value2));
    if (frame.f_1c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004993bc);
    }
    handle = gen_callee_c5c541_00050678(frame.f_1c);
    gen_callee_5725f3_002579ec(&frame.f_1c);
    entry = gen_callee_1e143a_000a25e8(handle);
    gen_callee_be5e01_00281b1c(&frame.f_20, (s32) entry->f_139);
    if (((void *) object) != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_cc26a2_000507c4(frame.f_18, gt_ptr_from_u32(value2));
    if (frame.f_18[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004993bc);
    }
    handle = gen_callee_18f7a7_00050678(frame.f_18[0]);
    gen_callee_5725f3_002579ec(frame.f_18);
    entry = gen_callee_702f2a_000a2608(handle);
    entry2 = GT_LOAD_P(GenObj_front_04_0004e69c_ptr, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499394);
    }
    result = GT_LOAD_FN(GenVfn_0004e69c_1, GT_LOAD_P(GenVt_0004e69c_ptr, entry2->f_0)->f_3c)(entry2);
    entry->f_139_u8 = result;
  }
  return;
}
