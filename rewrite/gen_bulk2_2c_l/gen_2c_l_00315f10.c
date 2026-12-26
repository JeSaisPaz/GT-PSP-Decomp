/* GT PSP EBOOT 0x00315f10 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00315f10(GenObj_2c_l_arg0_b21955 *value, u32 value2, u32 value3)
{
  GenFrame_00315f10 frame;
  u32 result;
  if (value->f_60 == '\0')
  {
    value->f_60_u8 = 1;
    GT_STORE_P(frame.f_20 , (void *) gen_func_00316284);
    GT_STORE_P(frame.f_1c , value);
    result = gen_callee2_0031792c(&frame.f_20, value2, value3, 0);
    value->f_5c = result;
  }
  return;
}
