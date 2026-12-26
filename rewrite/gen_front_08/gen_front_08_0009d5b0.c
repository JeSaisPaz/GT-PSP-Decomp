/* GT PSP EBOOT 0x0009d5b0 - leaf helper */
#include "gen_front_08.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d5b0(GenObj_front_08_arg0_679926 *value, s32 value2, GenObj_front_08_arg2_760271 *value3)
{
  float fvalue;
  if (value->f_54 != 0)
  {
    if (value2 < value->f_14)
    {
      fvalue = gen_callee_d9bbc2_00155344(value->f_54, value2, ((void *) value3) + 0x44, ((void *) value3) + 0x48, ((void *) value3) + 0x4c);
      value3->f_34 = fvalue;
      gen_callee_0bce33_0015535c(value->f_54_u32, value2, ((void *) value3) + 0x50, 0x80);
      return gen_callee_c07b34_001552bc(value->f_54_u32, value2, ((void *) value3) + 0x38, ((void *) value3) + 0x3c, ((void *) value3) + 0x40);
    }
  }
  return 0;
}
