/* GT PSP EBOOT 0x00317a0c - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317a0c(GenObj_2c_m_arg0_556b6e *value, u8 value2)
{
  gen_callee_0032a1f8(value);
  value->f_c = value2;
  value->f_14 = 0;
  value->f_4 = 0;
  value->f_8 = 0;
  *(volatile u8 *)&value->f_d = 0; /* gcc merged the two byte stores into sh a1, leaking value2's high byte into f_d */
  value->f_10 = 0;
  return;
}
