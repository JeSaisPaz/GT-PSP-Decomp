/* GT PSP EBOOT 0x002ee3fc - leaf helper */
#include "gen_bulk2_2c_f.h"

u32 gen_2c_f_002ee3fc(GenObj_2c_f_arg0_912cb7 *value, void *value2)
{
  GenFrame_002ee3fc frame;
  void *handle;
  gen_callee_002ee9b8(value2, value->f_15 ^ 1);
  if (value->f_14 == '\0')
  {
    return gen_callee_002ee3c0(value, gt_u32_from_ptr(value2));
  }
  else
  {
    gen_callee_002eeb70(frame.f_30, value2);
    frame.f_28 = value->f_8;
    frame.f_24 = value->f_4;
    frame.f_20 = 0;
    frame.f_2c = 0;
    gen_callee_0043b42c(&frame.f_24, &frame.f_2c, frame.f_30);
    handle = gen_callee_002ee96c(value2);
    gen_callee_002ed124(handle);
    handle = gen_callee_002ee96c(value2);
    return gen_callee_002ed068(handle, value2, value->f_15);
  }
}
