/* GT PSP EBOOT 0x002ff0a8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002ff0a8(GenObj_2c_retry_arg0_1b8ca4 *value, u32 value2)
{
  GenFrame_002ff0a8 frame;
  volatile u8 gt_stack_pad[8];
  (void) gt_stack_pad[0];
  s32 state;
  s32 offset;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, value->f_2c);
  handle = GT_LOAD_P(void, value->f_30);
  if (handle2 != handle)
  {
    state = ((s32) (((void *) handle) - ((void *) handle2))) >> 1;
    offset = 0;
    if (state != 1)
    {
      do
      {
        state = state >> 1;
        offset = offset + 1;
      }
      while (state != 1);
      offset = offset * 2;
    }
    frame.f_20 = value2;
    GT_STORE_P(frame.f_1c , value);
    gen_callee_f253cc_004456a4(handle2, handle, offset, &frame.f_20);
    gen_callee_a870b9_00445140(handle2, handle, &frame.f_20);
  }
  return;
}
