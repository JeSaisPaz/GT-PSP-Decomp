/* GT PSP EBOOT 0x0025b250 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_0025b250(void *value, void *object2)
{
  R4uFrame_0025b250 frame;
  void *handle;
  s32 state;
  r4u_callee_002a75dc(frame.f_1c);
  r4u_callee_002a798c(frame.f_1c, ((u64) ((u32 *) object2)[7] << 0x20) | ((u32 *) object2)[6]);
  handle = r4u_callee_002a7540(frame.f_1c);
  r4u_callee_00384f44(value, handle);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
