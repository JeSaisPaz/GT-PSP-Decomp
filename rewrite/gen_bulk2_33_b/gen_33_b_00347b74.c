/* GT PSP EBOOT 0x00347b74 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347b74(GenObj_33_b_arg0_b293d0 *object, GenObj_33_b_arg1_5f8e73 *object2)
{
  GenFrame_00347b74 frame;
  float fvalue;
  float fvalue2;
  fvalue = (float) gen_callee_00346720(object2);
  fvalue2 = GenSqrtF(fvalue);
  if (fvalue2 < 1.0000001e-06f)
  {
    object->f_c = 0x3f800000;
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    frame.f_28 = object2->f_8;
    frame.f_30 = object2->f_0;
    frame.f_2c = object2->f_4;
    gen_callee_003465e8(1.0f / fvalue2, &frame.f_30);
    gen_callee_00347b00(fvalue2, object, &frame.f_30);
  }
  return;
}
