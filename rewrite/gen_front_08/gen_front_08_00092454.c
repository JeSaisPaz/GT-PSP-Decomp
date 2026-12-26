/* GT PSP EBOOT 0x00092454 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00092454(GenObj_front_08_arg0_7ec936 *value, u32 value2, u32 value3, GenFp_00092454_object4 object4, u32 value5)
{
  GenFrame_00092454 frame;
  if (((value->f_a9 == '\0') || ((value->f_ac = value->f_ac + 1, value->f_a9 == '\0'))) && (value->f_b0 != 0))
  {
    frame.f_30[0] = value->f_b0;
    (*object4)(value5, 0, value, value2, value3, frame.f_30);
    value->f_b0_u32 = 0;
  }
  if ((value->f_ec == 1) && (((u8) value->f_f1) == '\x01'))
  {
    frame.f_30[1] = 0;
    (*object4)(value5, 1, value, value2, value3, frame.f_30 + 1);
    value->f_f1_u8 = 0;
  }
  return;
}
