/* GT PSP EBOOT 0x000d7e80 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d7e80_op(GenObj_rem_arg0_3cbb59 *value)
{
  GenFrame_000d7e80 frame;
  s32 state;
  GenObj_rem_000d7e80_ptr *entry;
  value->f_b0 = 0;
  state = gen_callee_38ebe5_000e08dc(GT_LOAD_P(s32, value->f_640));
  if (state != 0)
  {
    state = gen_callee_13d068_000e08b0(GT_LOAD_P(s32, value->f_640), frame.f_20);
    if (state == 0)
    {
      GT_LOAD_P(GenObj_rem_GenObjNest_000d7e80_1, value->f_130)->f_1a = GT_LOAD_P(GenObj_rem_GenObjNest_000d7e80_1, value->f_130)->f_1;
      value->f_5bf = 1;
      value->f_5c4 = 1;
    }
    else
    {
      entry = GT_LOAD_P(GenObj_rem_000d7e80_ptr, value->f_134);
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000d7e80_1, GT_LOAD_P(GenVt_000d7e80_ptr, entry->f_0)->f_3c)(entry, 0, ((u32 *) (void *) frame.f_20)[0], ((u32 *) (void *) frame.f_20)[1]);
      }
    }
    gen_callee_a59776_000e0910(GT_LOAD_P(s32, value->f_640));
  }
  return;
}
