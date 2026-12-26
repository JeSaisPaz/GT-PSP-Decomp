/* GT PSP EBOOT 0x002df0c0 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002df0c0(GenObj_2c_d_arg0_f60a38 *value)
{
  u8 *handle;
  handle = gen_callee_002d69a0((s32) value->f_1c);
  return (u8) (*handle);
}
