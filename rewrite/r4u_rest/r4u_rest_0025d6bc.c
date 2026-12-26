/* GT PSP EBOOT 0x0025d6bc - leaf helper */
#include "r4u_rest.h"

void *r4u_rest_0025d6bc(s32 value, u32 value2)
{
  return gt_ptr_from_u32(r4u_callee_002a23cc(value2, value + 8));
}
