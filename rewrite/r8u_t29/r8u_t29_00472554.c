/* GT PSP EBOOT 0x00472554 - leaf helper */
#include "r8u_t29.h"

void *r8u_t29_00472554(void *value, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_0047064c(value, gt_ptr_from_u32(value2));
  gen_callee2_00471d90(value, value3);
  return value;
}
