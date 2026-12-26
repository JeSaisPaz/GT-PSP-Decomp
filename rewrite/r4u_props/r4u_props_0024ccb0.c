/* GT PSP EBOOT 0x0024ccb0 - leaf helper */
#include "r4u_props.h"

void *r4u_props_0024ccb0(void)
{
  if ((*((s32 *) (GT_LOAD_P(void, r4u_ptr_004f28e8) + 0x6c))) != 0)
  {
    r4u_callee_00352940();
  }
  r4u_callee_00350fb8(0x8002);
  r4u_callee_00350fb8(2);
  return r4u_callee_00354874(0x6d);
}
