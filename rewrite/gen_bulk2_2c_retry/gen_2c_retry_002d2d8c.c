/* GT PSP EBOOT 0x002d2d8c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_2c_retry_002d2d8c_ptr2 *gen_2c_retry_002d2d8c(s32 value, GenObj_2c_retry_arg1_5f5451 *value2)
{
  GenObj_2c_retry_002d2d8c_ptr *entry;
  u32 result;
  s32 state;
  GenObj_2c_retry_002d2d8c_ptr2 *entry2;
  entry2 = 0;
  entry = gen_callee_367b6e_002d23fc(value + 8);
  if (entry != 0)
  {
    if (((value2->f_4 ^ 1) & 1) == 0)
    {
      gen_callee_79f3df_002d2c34(entry);
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002d2d8c_ptr, entry->f_0);
    }
    else
    {
      gen_callee_4f0af9_002d2d28(entry);
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002d2d8c_ptr, entry->f_0);
    }
    state = GT_LOAD_FN(GenVfn_002d2d8c_1, GT_LOAD_P(GenVt_002d2d8c_ptr, entry->f_0)->f_28)(entry, value2);
    entry2 = (void *) entry;
    if (state == 0)
    {
      entry2 = 0;
      gen_callee_f7bafc_002d2398(value, entry);
    }
    result = gen_callee_9aa1a9_0043a24c(value + 8, entry);
    gen_callee_c58762_00326934(value + 0x40, result, 0);
    gen_callee_c58762_00326934(value + 0x50, result, 0);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_002d2d8c_2, GT_LOAD_P(GenVt_002d2d8c_ptr2, entry2->f_0)->f_c)(1.0f, entry2, 0);
    }
  }
  return entry2;
}
