/* GT PSP EBOOT 0x00354e84 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354e84(GenObj_33_e_arg0_1db263 *value)
{
  if (value == 0)
  {
    value = GT_LOAD_P(void, gen_ptr_005690d4);
  }
  gen_callee_00476ad8();
  gen_callee_00476c48(0);
  gen_data_00568e34 = gen_callee_00476c40(value->f_8, 0, gen_data_00568e30, 0);
  return;
}
