/* GT PSP EBOOT 0x00290948 - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up76_00290948(GenObj_up76_arg0_b513c2 *source, s32 input, void *target, s32 payload)
{
  void *data_ptr;
  u32 status;
  void *frame_ptr;
  status = input + payload;
  if ((source->f_18 < status) && ((source->f_18 = status, status != 0)))
  {
    frame_ptr = GT_LOAD_P(void, source->f_14);
    data_ptr = callee_414539_00331840(source->f_20, status);
    GT_STORE_P(source->f_14_ptr1 , data_ptr);
    if (frame_ptr != 0)
    {
      status = source->f_18;
      if (source->f_1c <= source->f_18)
      {
        status = source->f_1c;
      }
      callee_4306e1_00375a88(data_ptr, frame_ptr, status);
      callee_8db338_00331254(frame_ptr);
    }
    source->f_1c = source->f_18;
  }
  if ((target == 0) || (payload == 0))
  {
    return;
  }
  callee_4306e1_00375a88((void *) (((u8 *) GT_LOAD_P(void, source->f_14)) + input), target, payload);
  return;
}
