/* GT PSP EBOOT 0x002c7788 - leaf helper */
#include "r5_up109.h"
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

void r5_up109_002c7788(u8 *source, GenObj_up109_arg1_b293d0 *source_object)
{
  u32 flags;
  u32 bits;
  u32 masked_bits;
  GenObj_up109_arg1_b293d0 *node;
  u32 *data_ptr;
  u32 *frame_ptr;
  frame_ptr = ((void *) source_object) + 0x40;
  node = (void *) (source + 0x60);
  do
  {
    flags = source_object->f_4;
    bits = source_object->f_8;
    masked_bits = source_object->f_c;
    node->f_0 = source_object->f_0;
    source_object = ((void *) source_object) + 0x10;
    data_ptr = ((void *) node) + 0x10;
    node->f_4 = flags;
    node->f_8 = bits;
    node->f_c = masked_bits;
    node = (void *) data_ptr;
  }
  while (((void *) source_object) != frame_ptr);
  *data_ptr = source_object->f_0;
  return;
}
