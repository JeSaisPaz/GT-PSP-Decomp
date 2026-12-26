/* GT PSP EBOOT 0x0025d6ac - leaf helper */
#include "r4u_rest.h"

void *r4u_rest_0025d6ac(s32 value, u32 value2)
{
  return gt_ptr_from_u32(r4u_callee_002a2404(value2, value + 8));
}
