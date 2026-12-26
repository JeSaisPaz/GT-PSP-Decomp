/* GT PSP EBOOT 0x002d9674 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002d9674(GenObj_2c_c_arg0_77657a *value)
{
  if (value->f_78 != 0)
  {
    gen_data_0053c668 = gen_data_0053c668 + (-1);
  }
  if (value->f_70 != 0)
  {
    gen_data_0053c670 = gen_data_0053c670 + (-1);
    gen_callee_002d9504();
  }
  if ((((s32) gen_data_0053c668) < 1) && (((s32) gen_data_0053c66c) < 1))
  {
    gen_callee_002dab40(0);
  }
  return;
}
