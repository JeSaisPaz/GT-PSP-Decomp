/* GT PSP EBOOT 0x000496a0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_000496a0(u32 value, u32 value2, s32 value3, GenObj_front_04_arg3_32b401 *object4)
{
  GenFrame_000496a0 frame;
  void *handle;
  u32 result;
  u32 result2;
  GenObj_front_04_000496a0_ptr *entry;
  (void) value;
  (void) value2;
  if (1 < value3)
  {
    gen_callee_233c0a_00049660(frame.f_30, gt_ptr_from_u32(value2));
    if (frame.f_30[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499198);
    }
    handle = gen_callee_082a60_000493d8(frame.f_30[0]);
    gen_callee_5725f3_002579ec(frame.f_30);
    entry = GT_LOAD_P(GenObj_front_04_000496a0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    result = GT_LOAD_FN(GenVfn_000496a0_1, GT_LOAD_P(GenVt_000496a0_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_front_04_000496a0_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    result2 = GT_LOAD_FN(GenVfn_000496a0_1, GT_LOAD_P(GenVt_000496a0_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_e87000_0009322c(handle, result, result2);
  }
  return;
}
