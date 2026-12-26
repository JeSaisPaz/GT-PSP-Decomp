/* GT PSP EBOOT 0x000d78dc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000d78dc_op(GenObj_rem_arg0_3f4d0c *value)
{
  s32 state;
  s32 state2;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  state2 = 0;
  while (offset = state2, state2 = gen_callee_7de2b6_000d5f80(value), offset < state2)
  {
    state = gen_callee_fffe92_000e45e8(gt_ptr_from_u32(offset2 + value->f_c0));
    offset2 = offset2 + 0x2f8;
    state2 = offset + 1;
    if (state != 0)
    {
      GT_LOAD_FN(GenVfn_000d78dc_1, GT_LOAD_P(GenVt_000d78dc_obj1, ((GenObj_rem_000d78dc_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_38)(GT_LOAD_P(void, value->f_148), offset);
    }
  }

  return;
}
