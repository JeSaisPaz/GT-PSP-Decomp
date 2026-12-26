/* GT PSP EBOOT 0x002c8ff8 - leaf helper */
#include "r5_up110.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

GenObj_up110_002c8ff8_tmp *r5_up110_002c8ff8(GenObj_up110_arg0_8042cc *source, s32 input, u32 target, s32 payload)
{
  GenObj_up110_002c8ff8_tmp *node;
  s32 data_ptr;
  u32 byte_position;
  GenObj_up110_002c8ff8_tmp4 *next_node;
  u32 slot;
  void *frame_ptr;
  GenObj_up110_002c8ff8_tmp *outcome;
  source = ((void *) source) + (input * 0xec);
  slot = 0;
  node = 0;
  if (source->f_41d != '\0')
  {
    frame_ptr = ((void *) source) + 0x334;
    next_node = GT_LOAD_P(GenObj_up110_002c8ff8_tmp4, source->f_3e0);
    callee_00330888(frame_ptr);
    byte_position = next_node->f_c;
    if (byte_position == 0)
    {
      node = 0;
    }
    else
    {
      do
      {
        node = callee_eeaf5c_00320ab8(next_node, slot);
        slot = slot + 1;
        if (payload == 0)
        {
          if (target <= node->f_c)
          {
            node->f_10 = 1;
            goto label_1;
          }
          data_ptr = node->f_10;
        }
        else
        {
          data_ptr = node->f_10;
        }
        if (data_ptr != 0)
        {
          node->f_10 = data_ptr + 1;
          if (3 < data_ptr + 1)
          {
            node->f_10 = 0;
          }
        }
      }
      while (byte_position != slot);
      node = 0;
    }
    label_1:
    if (byte_position != 0)
    {
      if (node == 0)
      {
        node = callee_eeaf5c_00320ab8(next_node, byte_position - 1);
        node->f_10 = 1;
      }
      slot = 0;
      do
      {
        outcome = callee_b096a8_00320ab8(next_node, slot);
        if (outcome->f_10 != 0)
          break;
        slot = slot + 1;
      }
      while (slot < byte_position);
      if (slot != 0)
      {
        callee_00320a60(next_node, slot);
        callee_00330c1c(frame_ptr);
      }
    }

    callee_00330b24(frame_ptr);
  }
  return node;
}
