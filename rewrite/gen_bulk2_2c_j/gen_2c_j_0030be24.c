/* GT PSP EBOOT 0x0030be24 - leaf helper */
#include "gen_bulk2_2c_j.h"

void *gen_2c_j_0030be24(u32 value1, u32 value2, void *object3, u32 value4, u32 value5)
{
  u32 address[4];
  address[0] = ((u32 *) gt_ptr_from_u32(value4))[0];
  address[1] = ((u32 *) gt_ptr_from_u32(value4))[1];
  address[2] = 0;
  address[3] = 0;
  return gt_ptr_from_u32(gen_callee_0030b840(value1, value2, object3, address, (u8) value5));
}
