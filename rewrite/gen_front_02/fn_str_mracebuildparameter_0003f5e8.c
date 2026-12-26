/* GT PSP EBOOT 0x0003f5e8 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracebuildparameter_0003f5e8(u32 value, u32 value2, s32 value3, GenObj_front02_arg3_10c2ea *object4)
{
  GenFrame_0003f5e8 frame;
  GenObj_front02_0003f5e8_tmp *entry;
  u32 result;
  GenObj_front02_0003f5e8_ptr *entry2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_0003f5a8(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004987cc);
    }
    entry = gen_callee_0003f404(frame.f_20[0]);
    entry2 = GT_LOAD_P(GenObj_front02_0003f5e8_ptr, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_00257b7c(gen_str_004987c4);
    }
    result = GT_LOAD_FN(GenVfn_0003f5e8_1, GT_LOAD_P(GenVt_0003f5e8_ptr, entry2->f_0)->f_3c)(entry2);
    entry->f_84 = result;
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
