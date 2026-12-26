/* GT PSP EBOOT 0x000532f8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_000532f8(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_5e6704 *object4)
{
  GenFrame_000532f8 frame;
  void *handle;
  u32 result;
  GenObj_front_04_000532f8_ptr *entry;
  (void) value2;
  if (value3 == 0)
  {
    gen_callee_cc26a2_000507c4(&frame.f_1c, gt_ptr_from_u32(value2));
    if (frame.f_1c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a188);
    }
    handle = gen_callee_c5c541_00050678(frame.f_1c);
    handle = gen_callee_b9cd0e_000a23d4(handle);
    gen_callee_6e05c0_00281b1c(frame.f_18, handle);
    if (object != frame.f_18)
    {
      gen_callee_421647_00257ad8(object, frame.f_18[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_18);
    return gen_callee_5725f3_002579ec(&frame.f_1c);
  }
  else
  {
    gen_callee_cc26a2_000507c4(&frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a188);
    }
    handle = gen_callee_c5c541_00050678(frame.f_20);
    entry = GT_LOAD_P(GenObj_front_04_000532f8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    result = GT_LOAD_FN(GenVfn_000532f8_1, GT_LOAD_P(GenVt_000532f8_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_d133b6_000a23f4(handle, result);
    return gen_callee_5725f3_002579ec(&frame.f_20);
  }
}
