/* GT PSP EBOOT 0x00331e30 - leaf helper */
#include "gen_bulk2_2c_t.h"

void *gen_2c_t_00331e30(u32 value, u32 value2, u32 value3)
{
  (void) value;
  return gt_ptr_from_u32(gen_callee_00331ddc(value2, value3));
}
