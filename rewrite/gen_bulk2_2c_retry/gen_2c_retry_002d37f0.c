/* GT PSP EBOOT 0x002d37f0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d37f0(float fvalue, float fvalue2, float fvalue3, GenObj_2c_retry_arg3_7e298e *object4)
{
  GenFrame_002d37f0 frame;
  volatile u8 gt_stack_pad[8];
  (void) gt_stack_pad[0];
  float fvalue4;
  float fvalue5;
  gen_callee_cacfcc_003458ac(fvalue2, &frame.f_30, frame.f_2c);
  fvalue4 = (float) gen_callee_d3878e_00363c70(GenDivF(GenMulF(fvalue2, GenMulF(fvalue3, 0.3465736f)), frame.f_30));
  frame.f_30 = GenMulF(frame.f_30, fvalue4);
  fvalue5 = GenDivF(1.0f, GenAddF(frame.f_30, 1.0f));
  fvalue = GenMulF(fvalue, fvalue5);
  object4->f_10 = GenMulF(GenSubF(1.0f, frame.f_30), fvalue5);
  object4->f_0 = GenMulF(frame.f_30, fvalue);
  object4->f_4 = GenMulF(fvalue, 0.0f);
  object4->f_8 = GenMulF(GenNegF(frame.f_30), fvalue);
  object4->f_c = GenMulF(GenMulF(frame.f_2c[0], -2.0f), fvalue5);
  return;
}
