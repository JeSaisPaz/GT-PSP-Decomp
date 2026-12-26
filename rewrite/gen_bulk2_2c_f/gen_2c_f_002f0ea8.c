/* GT PSP EBOOT 0x002f0ea8 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0ea8(GenObj_2c_f_arg0_4916fa *value)
{
  value->f_426 = 0;
  value->f_427 = 0;
  gen_callee_002f6d8c(value, 0x1e0, 0x110, 1, 0, 0);
  gen_callee_002f6d8c(((void *) value) + 0xd4, 0x1e0, 0x110, 1, 0, 0);
  gen_callee_002f6d8c(((void *) value) + 0x350, 0x1e0, 0x110, 0xb, 0, 0);
  gen_callee_002f0e9c(value);
  return;
}
