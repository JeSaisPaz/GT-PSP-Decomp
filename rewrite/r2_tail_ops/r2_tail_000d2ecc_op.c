/* GT PSP EBOOT 0x000d2ecc - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d2ecc_op(GenObj_t11_arg0_0a8bc1 *state, s32 index)
{
  s8 present;
  GenObj_t11_000d2ecc_tmp *record;
  u64 timestamp;
  u32 count;
  union { GT_PTR32(void) ptr; u32 bits; } count_bits;
  if (index < 0)
  {
    return (s8) (0);
  }
  GT_STORE_P(count_bits.ptr , r2_fn_d_000d5f80(state));
  count = count_bits.bits;
  if (((s32) ((u32)index)) >= ((s32) count))
  {
    return (s8) (0);
  }
  r2_fn_000cdfbc(state->f_618, index, 0);
  record = GT_LOAD_P(GenObj_t11_000d2ecc_tmp, state->f_c0_item) + index;
  r2_fn_000da24c(state, 1, 0);
  present = record->f_2b4;
  if ((present != 0) && (record->f_4 == 1))
  {
    record->f_2c8 = 0;
    timestamp = r2_fn_000d5c24(state, 0, *((u32 *) (((void *) state) + 0x90)), *((u32 *) (((void *) state) + 0x94)));
    record->f_2d0 = timestamp;
    record->f_2b4_u8 = 0;
  }
  r2_fn_a_000d5bbc(state, 0, 0);
  return (s8) (present);
}
