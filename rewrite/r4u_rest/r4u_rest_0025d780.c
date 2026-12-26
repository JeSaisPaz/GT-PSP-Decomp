/* GT PSP EBOOT 0x0025d780 - leaf helper */
#include "r4u_rest.h"

void *r4u_rest_0025d780(s32 value, u32 value2)
{
  r4u_callee_00271f54(value + 8, gt_ptr_from_u32(value2));
  return gt_ptr_from_u32(r4u_callee_002a2404(value2, value + 0x14));
}
