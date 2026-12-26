/* GT PSP EBOOT 0x002d1f94 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d1f94(float fvalue, GenObj_2c_retry_arg1_41f6d0 *value2)
{
  s8 state;
  s32 state2;
  if (value2->f_21 != '\0')
  {
    if (value2->f_1d == '\0')
    {
      state = value2->f_20;
      goto label_1;
    }
    state2 = gen_callee_978b1b_002b8138(GT_LOAD_P(s32, value2->f_28));
    if (state2 == 0)
    {
      value2->f_20_u8 = 1;
      return;
    }
  }
  state = value2->f_20;
  label_1:
  if (state == '\0')
  {
    value2->f_1d_u8 = 1;
    gen_callee_ccb933_002b7fac(GenMulF(value2->f_c, fvalue), GT_LOAD_P(s32, value2->f_28));
    gen_callee_4c1cb3_002b7f80(GenMulF(value2->f_10, value2->f_14), GT_LOAD_P(s32, value2->f_28));
    gen_callee_1eb0a6_002b7f54(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value2->f_18))), GenMulF((float) ((s32) value2->f_1c), 0.007874016f), GT_LOAD_P(s32, value2->f_28));
    gen_callee_2bf82c_002b81a8(GT_LOAD_P(s32, value2->f_28));
    return;
  }

  return;
}
