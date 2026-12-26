/* GT PSP EBOOT 0x0021f7a8 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021f7a8(GenObj_save_21_arg0_8b030b *value)
{
  if (value->f_6c != 0)
  {
    gen_callee_b1984c_002b5144(value, 0, 0);
    gen_callee_8940b3_00331254(value->f_6c_u32);
    value->f_6c_u32 = 0;
  }
  return;
}
