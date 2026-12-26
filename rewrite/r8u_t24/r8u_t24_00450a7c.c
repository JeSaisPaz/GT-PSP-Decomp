/* GT PSP EBOOT 0x00450a7c - leaf helper */
#include "r8u_t24.h"

void r8u_t24_00450a7c(GenObj_t24_arg0_3c9c77 *value, s32 value2)
{
  gen_callee_003618fc(value);
  gen_callee_004508c4(value, ((void *) value) + 0x6c);
  value->f_74 = 0;
  value->f_75 = 0;
  value->f_70 = 0;
  value->f_10 = 0;
  value->f_78 = value2;
  if (value2 == 0)
  {
    value->f_14 = gen_data_00491f70;
    return;
  }
  value->f_14 = gen_data_00491f64;
  return;
}
