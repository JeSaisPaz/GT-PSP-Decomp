/* GT PSP EBOOT 0x000dacfc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000dacfc_op(float fvalue, GenObj_rem_arg1_6e5f3f *value2, s32 value3, s32 value4, s32 value5)
{
  GenObj_rem_000dacfc_tmp *entry;
  GenObj_rem_000dacfc_ptr *entry2;
  u32 result;
  entry = gen_callee_7b1d22_000d6588(value2, value3);
  if (entry != 0)
  {
    entry->f_10 = value4;
    entry2 = GT_LOAD_P(GenObj_rem_000dacfc_ptr, value2->f_134);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_000dacfc_1, GT_LOAD_P(GenVt_000dacfc_ptr, entry2->f_0)->f_90)(entry2, value3, value4, (s32) GenMulF(fvalue, 1000.0f), value5);
    }
  }
  if (0 < value4)
  {
    if ((value5 < 3) || ((result = 1, (4 < value5) && ((result = 2, value5 != 5)))))
    {
      result = 0;
    }
    gen_callee_a33382_000e4a0c(value2->f_c0 + (value3 * 0x2f8), result);
  }
  return 1;
}
