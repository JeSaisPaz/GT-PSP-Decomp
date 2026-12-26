/* GT PSP EBOOT 0x0025950c - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025950c(s32 *object)
{
  s32 state;
  if (((*object) == 0) || ((state = r4u_callee_002594f4(gt_ptr_from_u32(*object)), state == 0)))
  {
    return 0;
  }
  return 1;
}
