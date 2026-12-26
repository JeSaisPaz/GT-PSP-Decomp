/* GT PSP EBOOT 0x000b98f8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000b98f8_op(float fvalue, GenObj_rem_arg1_c73d19 *object2, GenObj_rem_arg2_59f172 *value3, GenObj_rem_arg3_47d7be *object4, s32 value5)
{
  s32 state;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if (object2->f_0 != '\0')
  {
    fvalue2 = gen_callee_6c03ed_000b96bc(object2, value3, object4, gt_ptr_from_u32(value5), 0);
    fvalue3 = (float) gen_callee_7abac9_000b7664(fvalue2, object2, value3);
    fvalue5 = value3->f_10;
    fvalue6 = value3->f_8;
    if ((-0x7f) < object2->f_2)
    {
      fvalue5 = GenAddF(fvalue5, GenMulF((float) ((s32) object2->f_2), 0.2777778f));
    }
    if (*(u8 *) gt_ptr_from_u32(object4->f_0_u32 + ((s32) object2->f_12) + 0x1318) == '\0')
    {
      fvalue4 = (float) gen_callee_bc7765_001428c0(gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000b98f8_1, object4->f_0)->f_4b0), value5 + 0x160);
      fvalue6 = GenMulF(fvalue6, fvalue4);
    }
    fvalue5 = GenAddF(fvalue5, GenMulF(fvalue6, fvalue3));
    if ((gen_u8_004df050 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004df050), state != 0)))
    {
      gen_fdata_004df0a8 = 5.555556f;
      gen_callee_a3228d_00360494(gen_arru8_004df050);
    }
    if (fvalue5 <= fvalue)
    {
      if (fvalue5 < gen_fdata_004df0a8)
      {
        return gen_fdata_004df0a8;
      }
      return fvalue5;
    }
  }
  return fvalue;
}
