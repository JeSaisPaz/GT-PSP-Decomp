/* GT PSP EBOOT 0x0004977c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_0004977c(u32 value, u32 value2, s32 value3, GenObj_front_04_arg3_6c3592 *object4)
{
  GenFrame_0004977c frame;
  void *handle;
  u32 result;
  GenObj_front_04_0004977c_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_233c0a_00049660(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499198);
    }
    handle = gen_callee_082a60_000493d8(frame.f_20[0]);
    gen_callee_5725f3_002579ec(frame.f_20);
    entry = GT_LOAD_P(GenObj_front_04_0004977c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    result = GT_LOAD_FN(GenVfn_0004977c_1, GT_LOAD_P(GenVt_0004977c_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_b140dd_00093290(handle, result);
  }
  return;
}
