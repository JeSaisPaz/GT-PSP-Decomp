/* GT PSP EBOOT 0x000a5f10 - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000a5f10_op(GenObj_t02_arg0_05a661 *arg)
{
  GenFrame_000a5f10 frame;
  float *ref;
  float *ref_b;
  float fvalue;
  ref = &frame.f_20;
  fvalue = 0.0f;
  if ((arg->f_c != 0) && (arg->f_18 != '\0'))
  {
    frame.f_14 = 0.0f;
    frame.f_1c = 0.0f;
    frame.f_20 = (float) r2_fn_00152104(0.0f, arg->f_c);
    ref_b = &frame.f_18;
    if (!((frame.f_1c) < (frame.f_20)))
    {
      ref = &frame.f_1c;
    }
    frame.f_18 = GenSubF(1.0f, *ref);
    if (!((frame.f_14) < (GenSubF(1.0f, *ref))))
    {
      ref_b = &frame.f_14;
    }
    fvalue = *ref_b;
  }
  return fvalue;
}
