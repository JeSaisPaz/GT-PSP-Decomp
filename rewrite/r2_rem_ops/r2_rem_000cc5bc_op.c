/* GT PSP EBOOT 0x000cc5bc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cc5bc_op(GenObj_rem_arg0_9a37bf *value, u32 value2, u32 value3)
{
  GenFrame_000cc5bc frame;
  GenObj_rem_000cc5bc_ptr *entry;
  u32 *handle;
  entry = gen_callee_000d8d28(value2, value3);
  frame.f_20 = (float) GT_LOAD_FN(GenVfn_000cc5bc_1, GT_LOAD_P(GenVt_000cc5bc_ptr, entry->f_0)->f_1c)(entry);
  handle = gen_callee_000d6788(value2, value3);
  frame.f_1c = *handle;
  if (value->f_80 < frame.f_20)
  {
    gen_callee_000cc4fc(&value->f_80, &frame.f_20);
  }
  if (value->f_88 < frame.f_20)
  {
    gen_callee_000cc4fc(&value->f_88, &frame.f_20);
  }
  return;
}
