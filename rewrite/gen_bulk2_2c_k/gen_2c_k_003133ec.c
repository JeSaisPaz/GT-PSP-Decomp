/* GT PSP EBOOT 0x003133ec - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_003133ec(GenObj_2c_k_arg0_3025b1 *value)
{
  while (gen_callee2_00324c44(((void *) value) + 0x18d4), ((u8) value->f_19dc) != '\0')
  {
    gen_callee_00313240(value);
    gen_callee_00324c74(((void *) value) + 0x1900);
  }

  return;
}
