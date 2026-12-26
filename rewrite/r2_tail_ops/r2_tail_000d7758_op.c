/* GT PSP EBOOT 0x000d7758 - adapted operation */
#include "r2_tail_ops.h"

u8 *r2_tail_000d7758_op(GenObj_t07_arg0_36d0f9 *state, s32 index)
{
  u32 count;
  u8 *entry;
  if (index < 0)
  {
    return 0;
  }
  count = r2_fn_b_000d5f80(state);
  if (((s32) ((u32)index)) >= ((s32) count))
  {
    return 0;
  }
  entry = GT_LOAD_P(u8, state->f_c0_ptr) + index * 0x2f8 + 0x2e8;
  r2_fn_000e30b0(entry, index, state, state->f_5cc);
  return entry;
}
