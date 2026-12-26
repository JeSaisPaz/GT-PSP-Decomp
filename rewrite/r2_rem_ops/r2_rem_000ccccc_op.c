/* GT PSP EBOOT 0x000ccccc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ccccc_op(GenObj_rem_arg0_5b3e56 *value, u32 value2, u32 value3)
{
  GenObj_rem_000ccccc_ptr *entry;
  s32 state;
  s32 state2;
  s32 offset;
  u8 word;
  (void) value2;
  word = 1;
  entry = gen_callee2_000d8d28(value3, value2);
  state = GT_LOAD_FN(GenVfn_000ccccc_1, GT_LOAD_P(GenVt_000ccccc_ptr, entry->f_0)->f_8c)(entry);
  if (0 < state)
  {
    offset = 0;
    (void) state2;
    word = 1;
    while (1)
    {
      state2 = GT_LOAD_FN(GenVfn_000ccccc_2, GT_LOAD_P(GenVt_000ccccc_ptr, entry->f_0)->f_90)(entry, offset);
      if (state2 == 0)
      {
        word = 0;
      }
      else
      {
        value->f_5c = value->f_5c + 1;
      }
      offset = offset + 1;
      if (state == offset)
        break;
      (void) state2;
    }

  }
  value->f_5b = word;
  return;
}
