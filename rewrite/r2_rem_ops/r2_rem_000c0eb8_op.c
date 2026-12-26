/* GT PSP EBOOT 0x000c0eb8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000c0eb8_op(GenObj_rem_arg0_9d3597 *value, s32 value2, GenObj_rem_arg2_dcc0bc *object3)
{
  s32 state;
  GenObj_rem_000c0eb8_ptr *entry;
  u32 word;
  state = gen_calleefix1_000f6f74(value->f_10);
  word = 0;
  if (((-1) < value2) && (value2 < state))
  {
    entry = gen_calleefix1_000f6f9c(value->f_10, value2);
    word = 1;
    object3->f_0 = GenBitsF32((u32) entry->f_0);
    object3->f_4 = GenBitsF32((u32) entry->f_4);
    object3->f_8 = GenBitsF32((u32) entry->f_8);
    object3->f_c = GenBitsF32((u32) entry->f_c);
  }
  return word;
}
