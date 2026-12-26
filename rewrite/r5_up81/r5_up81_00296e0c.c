/* GT PSP EBOOT 0x00296e0c - leaf helper */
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

GenObj_up81_arg0_2d41f5 *r5_up81_00296e0c(GenObj_up81_arg0_2d41f5 *source_object, GenObj_up81_arg1_e6c0eb *source)
{
  GenFrame_00296e0c frame;
  u32 byte_position;
  u32 *data_ptr;
  GenObj_up81_00296e0c_tmp2 *node;
  u32 *frame_ptr;
  s32 slot;
  GenObj_up81_arg1_e6c0eb *next_node;
  u32 stride;
  s32 src_offset;
  callee_00294a70(source_object);
  next_node = (void *) GT_LOAD_P(GenObj_up81_00296e0c_tmp2, source_object->f_0);
  stride = (source->f_18 - source->f_14) >> 2;
  if (next_node == 0)
  {
    callee_00257b7c(gen_str_004ae3cc);
  }
  callee_00272aa0(frame.f_30);
  byte_position = (next_node->f_18 - next_node->f_14) >> 2;
  if (stride < byte_position)
  {
    callee_3bb134_00381798(&next_node->f_14, (void *) (((u8 *) GT_LOAD_P(void, next_node->f_14_ptr)) + (stride * 4)), gt_ptr_from_u32(next_node->f_18));
  }
  else
  {
    callee_384399_00381f30(&next_node->f_14, next_node->f_18, stride - byte_position, frame.f_30);
  }
  callee_3403e7_002579ec(frame.f_30);
  if (stride != 0)
  {
    src_offset = (s32) (stride * 4) - 4;
    byte_position = 0;
    node = GT_LOAD_P(GenObj_up81_00296e0c_tmp2, source_object->f_0);
    while (1)
    {
      slot = byte_position * 4;
      frame_ptr = (u32 *) (((u8 *) GT_LOAD_P(void, source->f_14_ptr)) + (s32) ((u32) src_offset));
      src_offset = src_offset - 4;
      byte_position = byte_position + 1;
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, node->f_14)) + slot);
      if (data_ptr != frame_ptr)
      {
        callee_421647_00257ad8(data_ptr, *frame_ptr);
      }
      if (stride <= byte_position)
        break;
      node = GT_LOAD_P(GenObj_up81_00296e0c_tmp2, source_object->f_0);
    }

  }
  return source_object;
}
