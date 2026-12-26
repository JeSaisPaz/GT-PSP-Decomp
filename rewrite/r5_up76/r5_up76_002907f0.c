/* GT PSP EBOOT 0x002907f0 - leaf helper */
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

void r5_up76_002907f0(GenObj_up76_arg0_aea59b *source, u32 input)
{
  u32 status;
  void *data_ptr;
  u32 lock_status;
  void *frame_ptr;
  if (input == 0)
  {
    if (source->f_14 != 0)
    {
      callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) source->f_14));
    }
    lock_status = 0;
    source->f_14_u32 = 0;
    source->f_18 = 0;
  }
  else
  {
    lock_status = source->f_18;
    if (input == lock_status)
    {
      status = source->f_1c;
      goto label_1;
    }
    frame_ptr = (void *) GT_LOAD_P(void, source->f_14_ptr2);
    source->f_18 = input;
    data_ptr = callee_a2d4b7_00331840(source->f_20, input);
    GT_STORE_P(source->f_14_ptr3 , data_ptr);
    if (frame_ptr == 0)
    {
      lock_status = source->f_18;
    }
    else
    {
      lock_status = source->f_18;
      if (source->f_1c <= source->f_18)
      {
        lock_status = source->f_1c;
      }
      callee_4306e1_00375a88(data_ptr, frame_ptr, lock_status);
      callee_8db338_00331254(frame_ptr);
      lock_status = source->f_18;
    }
  }
  status = source->f_1c;
  label_1:
  if (lock_status < status)
  {
    source->f_1c = lock_status;
  }

  return;
}
