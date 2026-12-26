/* GT PSP EBOOT 0x002bf490 - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bf490(u8 *source, u32 *source_object, s32 input)
{
  u32 flags;
  u32 bits;
  u32 masked_bits;
  GenObj_r5_2b_2c_tail_002bf490_ptr *node;
  u32 *data_ptr;
  GenObj_r5_2b_2c_tail_002bf490_ptr3 *next_node;
  flags = 0;
  if (0x117 < input)
  {
    data_ptr = (void *) (source + 0xc94);
    if ((gt_ptr_misalign(data_ptr, 4) | gt_ptr_misalign(source_object, 4)) == 0)
    {
      do
      {
        next_node = (void *) data_ptr;
        node = (void *) source_object;
        flags = next_node->f_4;
        bits = next_node->f_8;
        masked_bits = next_node->f_c;
        node->f_0 = next_node->f_0;
        data_ptr = ((void *) next_node) + 0x10;
        node->f_4 = flags;
        node->f_8 = bits;
        node->f_c = masked_bits;
        source_object = &node->f_10;
      }
      while (data_ptr != ((void *) (source + 0xda4)));
      flags = *data_ptr;
      node->f_14 = next_node->f_14;
      node->f_10 = flags;
    }
    else
    {
      do
      {
        next_node = (void *) data_ptr;
        node = (void *) source_object;
        flags = next_node->f_4;
        bits = next_node->f_8;
        masked_bits = next_node->f_c;
        data_ptr = ((void *) next_node) + 0x10;
        node->f_0 = next_node->f_0;
        node->f_4 = flags;
        node->f_8 = bits;
        node->f_c = masked_bits;
        source_object = &node->f_10;
      }
      while (data_ptr != ((void *) (source + 0xda4)));
      flags = next_node->f_14;
      node->f_10 = *data_ptr;
      node->f_14 = flags;
    }
    flags = 1;
  }
  return flags;
}
