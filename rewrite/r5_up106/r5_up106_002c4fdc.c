/* GT PSP EBOOT 0x002c4fdc - leaf helper */
#include "r5_up106.h"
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

u32 r5_up106_002c4fdc(u32 source, u32 input, u32 target)
{
  GenFrame_002c4fdc frame;
  s32 *data_ptr;
  GenObj_up106_002c4fdc_tmp *node;
  u32 flags;
  u32 bits;
  u32 masked_bits;
  GenObj_up106_002c4fdc_ptr2 *next_node;
  GenObj_up106_002c4fdc_ptr3 *list_node;
  u32 *frame_ptr;
  (void) source;
  (void) input;
  node = callee_002cf37c(gen_arrs32_004fc000, gt_ptr_from_u32(input));
  if (node != 0)
  {
    callee_0030c204(frame.f_50, target, 1);
    data_ptr = frame.f_90;
    frame_ptr = frame.f_50;
    do
    {
      list_node = (void *) frame_ptr;
      next_node = (void *) data_ptr;
      flags = list_node->f_4;
      bits = list_node->f_8;
      masked_bits = list_node->f_c;
      next_node->f_0 = list_node->f_0;
      frame_ptr = ((void *) list_node) + 0x10;
      next_node->f_4 = flags;
      next_node->f_8 = bits;
      next_node->f_c = masked_bits;
      data_ptr = (void *) (&next_node->f_10);
    }
    while (frame_ptr != ((u32 *) (((u8 *) frame.f_50) + 48)));
    flags = *frame_ptr;
    bits = list_node->f_14;
    next_node->f_18 = list_node->f_18;
    next_node->f_10 = flags;
    next_node->f_14 = bits;
    if (frame.f_90[0] == 0)
    {
      callee_b23514_002cf5c8(frame.f_90[8]);
      node->f_d = 1;
      node->f_4 = frame.f_90[8];
      node->f_8 = frame.f_90[4];
      node->f_c = 1;
      return 1;
    }
  }
  return 0;
}
