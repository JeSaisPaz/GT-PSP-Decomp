/* GT PSP EBOOT 0x00240adc - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00240adc(u32 *object, u32 value2, s32 value3)
{
  R4uFrame_00240adc frame;
  (void) value2;
  if (value3 < 1)
  {
    r4u_callee_002409b8(&frame.f_20, value2);
    if (GT_LOAD_P(R4uObjNest_00240adc_1, frame.f_20) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9e28);
    }
    r4u_callee_00281b1c(frame.f_1c, GT_LOAD_P(R4uObjNest_00240adc_1, frame.f_20)->f_18);
    if (object != frame.f_1c)
    {
      r4u_callee_00257ad8(object, frame.f_1c[0]);
    }
    r4u_callee_002579ec(frame.f_1c);
    r4u_callee_002579ec(&frame.f_20);
  }
  return;
}
