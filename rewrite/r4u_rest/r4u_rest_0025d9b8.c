/* GT PSP EBOOT 0x0025d9b8 - leaf helper */
#include "r4u_rest.h"

void *r4u_rest_0025d9b8(s32 value, u32 value2)
{
  return gt_ptr_from_u32(r4u_callee_002a25a8(value2, value + 8));
}
