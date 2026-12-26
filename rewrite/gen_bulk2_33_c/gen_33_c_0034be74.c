/* GT PSP EBOOT 0x0034be74 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034be74(GenObj_33_c_arg0_b293d0 *object, void *value2, void *value3)
{
  GenFrame_0034be74 frame;
  float fvalue;
  float fvalue2;
  fvalue = (float) gen_callee_003469a0(value2, value3);
  if (1.9999f < (fvalue + 1.0f))
  {
    object->f_c = 0x3f800000;
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    if (0.0f < (fvalue + 1.0f))
    {
      gen_callee_003469d0(&frame.f_48, value2, value3);
      frame.f_54 = frame.f_48;
      frame.f_50 = frame.f_44;
      frame.f_4c = frame.f_40;
      fvalue = (float) gen_callee_00346720(&frame.f_54);
      gen_callee_003465e8(1.0f / GenSqrtF(fvalue), &frame.f_54);
      fvalue = (float) gen_callee_003469a0(value2, value3);
      if (fvalue < (-1.0f))
      {
        fvalue = -1.0f;
      }
      else
        if (1.0f <= fvalue)
      {
        fvalue = 1.0f;
      }
      fvalue2 = gen_callee_00345f3c(fvalue);
    }
    else
    {
      frame.f_58 = 0;
      frame.f_5c = 0;
      frame.f_60 = 0x3f800000;
      gen_callee_0034b678(&frame.f_54, value3, &frame.f_60);
      fvalue2 = 3.1415927f;
    }
    gen_callee_00347b00(fvalue2, object, &frame.f_54);
  }
  return;
}
