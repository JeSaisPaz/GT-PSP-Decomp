/* GT PSP EBOOT 0x002972c0 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up81_002972c0(GenObj_up81_arg1_e6c0eb *source, GenObj_up81_arg1_e6c0eb *input)
{
  GenFrame_002972c0 frame;
  u32 byte_position;
  void *data_ptr;
  u32 *frame_ptr;
  s32 slot;
  u32 stride;
  GenObj_up81_002972c0_ptr2 *node;
  void *object_ptr;
  if (input != 0)
  {
    node = (void *) (&source->f_14);
    stride = (input->f_18 - input->f_14) >> 2;
    callee_00272aa0(frame.f_40);
    byte_position = (source->f_18 - source->f_14) >> 2;
    if (stride < byte_position)
    {
      callee_3bb134_00381798(node, (void *) (((u8 *) GT_LOAD_P(void, source->f_14_ptr)) + (stride * 4)), gt_ptr_from_u32(*((u32 *) (((void *) source) + 0x18))));
    }
    else
    {
      callee_680672_00381f30(node, source->f_18, stride - byte_position, frame.f_40);
    }
    callee_3403e7_002579ec(frame.f_40);
    if (stride != 0)
    {
      byte_position = 0;
      slot = 0;
      data_ptr = (void *) GT_LOAD_P(void, input->f_14_ptr);
      while (1)
      {
        byte_position = byte_position + 1;
        object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((void *) (((u8 *) data_ptr) + slot))));
        frame_ptr = (void *) (((u8 *) GT_LOAD_P(void, node->f_0)) + slot);
        slot = slot + 4;
        if (object_ptr == 0)
        {
          callee_00257b7c(gen_str_004ae328);
        }
        callee_00273444(frame.f_3c, object_ptr);
        if (frame_ptr != frame.f_3c)
        {
          callee_421647_00257ad8(frame_ptr, frame.f_3c[0]);
        }
        callee_3403e7_002579ec(frame.f_3c);
        if (stride <= byte_position)
          break;
        data_ptr = (void *) GT_LOAD_P(void, input->f_14_ptr);
      }

    }
  }
  return;
}
