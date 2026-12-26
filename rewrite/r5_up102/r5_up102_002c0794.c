/* GT PSP EBOOT 0x002c0794 - leaf helper */
#include "r5_up102.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up102_002c0794(u32 value, GenObj_up102_arg1_fcd9cb *value2, u8 *object3, float *object4, u32 *object5)
{
  (void) value;
  if (value2 == 0)
  {
    gen_callee_5f73be_002b5ed0(value, gt_u32_from_ptr(value2), object3, object4, object5);
    return;
  }
  gen_callee_a875ed_003304e0(((void *) value2) + 8);
  if (object3 != 0)
  {
    *object3 = value2->f_25b4 ^ 1;
  }
  if (object4 != 0)
  {
    *object4 = GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value2->f_25e4)), 2.2675737e-05f);
  }
  if (object5 != 0)
  {
    *object5 = 0;
  }
  gen_callee_bdf83c_0033057c(((void *) value2) + 8);
  return;
}
