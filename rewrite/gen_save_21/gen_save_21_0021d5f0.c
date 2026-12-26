/* GT PSP EBOOT 0x0021d5f0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021d5f0(GenObj_save_21_arg0_5c4f79 *value, u32 value2)
{
  s32 state;
  gen_callee_90b781_0021d59c(value);
  state = gen_callee_c6c91a_002b8318(value2, 1);
  value->f_14 = state;
  return (u8) (state != 0);
}
