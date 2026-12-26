/* GT PSP EBOOT 0x00313308 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00313308(GenObj_2c_k_arg0_c42e8e *value)
{
  if (((u8) value->f_19dd) != '\0')
  {
    value->f_19f0 = 0;
    value->f_19ec = 0;
    gen_callee_00324c74(((void *) value) + 0x1984);
    gen_callee_00324c44(((void *) value) + 0x1900);
    value->f_19dd_u8 = 0;
  }
  return;
}
