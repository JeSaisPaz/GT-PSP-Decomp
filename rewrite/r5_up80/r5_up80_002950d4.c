/* GT PSP EBOOT 0x002950d4 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_002950d4(GenObj_up80_arg0_d282e1 *source)
{
  GenFrame_002950d4 frame;
  s32 outcome;
  s32 byte_position;
  u32 *data_ptr;
  u32 *frame_ptr;
  s32 slot;
  u32 *object_ptr;
  u32 *dest_ptr;
  dest_ptr = GT_LOAD_P(void, source->f_18);
  object_ptr = GT_LOAD_P(void, source->f_14);
  frame_ptr = (void *) (((u8 *) object_ptr) + 4);
  if ((object_ptr != dest_ptr) && (dest_ptr != frame_ptr))
  {
    slot = ((u8 *) frame_ptr) - ((u8 *) object_ptr);
    do
    {
      outcome = callee_00376d4c();
      byte_position = slot >> 2;
      slot = slot + 4;
      data_ptr = (void *) (((u8 *) object_ptr) + (GenSrem(outcome, byte_position + 1) * 4));
      callee_0ea806_00272abc(frame.f_30, frame_ptr);
      if (data_ptr != frame_ptr)
      {
        callee_421647_00257ad8(frame_ptr, *data_ptr);
      }
      frame_ptr = (void *) (((u8 *) frame_ptr) + 4);
      if (data_ptr != frame.f_30)
      {
        callee_421647_00257ad8(data_ptr, frame.f_30[0]);
      }
      callee_3403e7_002579ec(frame.f_30);
    }
    while (dest_ptr != frame_ptr);
  }
  return;
}
