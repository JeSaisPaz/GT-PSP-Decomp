/* GT PSP EBOOT 0x000498b0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_000498b0(u32 value, u32 value2, s32 value3, GenObj_front_04_arg3_e0e090 *object4)
{
  GenFrame_000498b0 frame;
  void *handle;
  u32 result;
  GenObj_front_04_000498b0_ptr *entry;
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
    entry = GT_LOAD_P(GenObj_front_04_000498b0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    result = GT_LOAD_FN(GenVfn_000498b0_1, GT_LOAD_P(GenVt_000498b0_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_c6a703_000930a0(handle, result);
  }
  return;
}
