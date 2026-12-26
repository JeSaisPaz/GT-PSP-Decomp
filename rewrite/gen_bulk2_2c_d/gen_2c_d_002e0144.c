/* GT PSP EBOOT 0x002e0144 - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 gen_2c_d_002e0144(GenObj_2c_d_arg0_86066b *value, u32 value2)
{
  s32 offset;
  offset = gen_callee_002e0120(value, value2, gen_data_004b2128);
  value->f_4c = value->f_4c + offset;
  return offset;
}
