/* GT PSP EBOOT 0x0031a5e8 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031a5e8(u32 value, u8 value2)
{
  u32 result;
  (void) value;
  result = gen_callee_0031a528(value);
  return (u8) (gen_callee_0031a390(gt_ptr_from_u32(result), value2));
}
