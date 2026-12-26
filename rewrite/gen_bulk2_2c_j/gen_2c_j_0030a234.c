/* GT PSP EBOOT 0x0030a234 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030a234(GenObj_2c_j_arg0_c8dd06 *value)
{
  void *handle;
  handle = ((void *) value) + 4;
  gen_callee_00330888(handle);
  if (value->f_a4 != 3)
  {
    gen_callee_00330b2c(handle);
  }
  return gen_callee2_00330b24(handle);
}
