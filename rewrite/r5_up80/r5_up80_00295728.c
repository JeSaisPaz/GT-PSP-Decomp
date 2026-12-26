/* GT PSP EBOOT 0x00295728 - leaf helper */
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

GenObj_up80_arg0_a0643e *r5_up80_00295728(GenObj_up80_arg0_a0643e *source_object, GenObj_up80_arg1_4d9e03 *source, s32 input, s32 target)
{
  u32 *data_ptr;
  GenObj_up80_arg1_4d9e03 *node;
  u32 *frame_ptr;
  s32 byte_position;
  s32 slot;
  s32 stride;
  callee_00294c1c(source_object, target - input);
  if (input < target)
  {
    slot = input << 2;
    stride = 0;
    node = GT_LOAD_P(GenObj_up80_arg1_4d9e03, source_object->f_0);
    while (1)
    {
      byte_position = stride * 4;
      frame_ptr = (void *) (((u8 *) GT_LOAD_P(void, source->f_14)) + slot);
      stride = stride + 1;
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, node->f_14)) + byte_position);
      slot = slot + 4;
      if (data_ptr != frame_ptr)
      {
        callee_421647_00257ad8(data_ptr, *frame_ptr);
      }
      if ((target - input) == stride)
        break;
      node = GT_LOAD_P(GenObj_up80_arg1_4d9e03, source_object->f_0);
    }

  }
  return source_object;
}
