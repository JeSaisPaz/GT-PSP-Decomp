/* GT PSP EBOOT 0x00315fb0 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00315fb0(GenObj_2c_l_arg0_6bbe0f *value)
{
  gen_callee2_00330888(gt_u32_from_ptr(value));
  value->f_2c = 1;
  gen_callee_00330ca0(value);
  gen_callee2_00330b24(value);
  return;
}
