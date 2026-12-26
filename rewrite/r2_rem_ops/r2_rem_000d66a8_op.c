/* GT PSP EBOOT 0x000d66a8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000d66a8_op(GenObj_rem_arg0_e05e58 *value, u32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenObj_rem_000d66a8_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d66a8_ptr, value->f_134);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000d66a8_1, GT_LOAD_P(GenVt_000d66a8_ptr, entry->f_0)->f_94)(entry, value2, value3, value4);
  }
  return 1;
}
