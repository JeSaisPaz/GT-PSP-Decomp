/* GT PSP EBOOT 0x0031bcd4 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031bcd4(u32 value, u32 value2)
{
  s32 state;
  state = gen_callee_0031bbac(gt_ptr_from_u32(value), gt_ptr_from_u32(value2));
  if (state != 0)
  {
    gen_callee_0031bc48(value, value2);
  }
  return (u8) (state != 0);
}
