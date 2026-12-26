/* GT PSP EBOOT 0x002f21a4 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f21a4(GenObj_2c_f_arg0_f43dd0 *value, u32 value2, u32 value3, GenObj_2c_f_arg3_b293d0 *object4, GenObj_2c_f_arg4_5f8e73 *object5)
{
  GenFrame_002f21a4 frame;
  if (value->f_9c != 0)
  {
    frame.f_1c = 0;
    frame.f_18 = 0x3f800000;
    frame.f_20 = 0;
    frame.f_24 = 0;
    if (object4 != 0)
    {
      frame.f_18 = object4->f_c;
      frame.f_24 = object4->f_0;
      frame.f_20 = object4->f_4;
      frame.f_1c = object4->f_8;
    }
    frame.f_28 = 0;
    frame.f_2c = 0;
    frame.f_30 = 0;
    if (object5 != 0)
    {
      frame.f_28 = object5->f_8;
      frame.f_30 = object5->f_0;
      frame.f_2c = object5->f_4;
    }
    gen_callee_002f1d60(value, value->f_8c, &frame.f_24, &frame.f_30, value2, value3);
  }
  return;
}
