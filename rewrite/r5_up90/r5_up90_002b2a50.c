/* GT PSP EBOOT 0x002b2a50 - leaf helper */
#include "r5_up90.h"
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

u64 r5_up90_002b2a50(u32 *source_object)
{
  GenFrame_002b2a50 frame;
  u32 *data_ptr;
  u32 flags;
  u32 bits;
  u32 masked_bits;
  GenObj_up90_002b2a50_ptr2 *node;
  GenObj_up90_002b2a50_ptr3 *next_node;
  u32 *frame_ptr;
  callee_0030ac60(frame.f_50, *source_object);
  data_ptr = frame.f_90;
  frame_ptr = frame.f_50;
  do
  {
    next_node = (void *) frame_ptr;
    node = (void *) data_ptr;
    flags = next_node->f_4;
    bits = next_node->f_8;
    masked_bits = next_node->f_c;
    node->f_0 = next_node->f_0;
    frame_ptr = ((void *) next_node) + 0x10;
    node->f_4 = flags;
    node->f_8 = bits;
    node->f_c = masked_bits;
    data_ptr = &node->f_10;
  }
  while (frame_ptr != ((u32 *) (((u8 *) frame.f_50) + 48)));
  flags = *frame_ptr;
  bits = next_node->f_14;
  node->f_18 = next_node->f_18;
  node->f_10 = flags;
  node->f_14 = bits;
  return frame.f_80;
}
