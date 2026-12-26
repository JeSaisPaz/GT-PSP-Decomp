/* GT PSP EBOOT 0x002c9174 - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002c9174(float source, GenObj_up111_arg1_a1940c *source_object)
{
  GenObj_up111_002c9174_tmp2 *node;
  s32 byte_position;
  u8 *scan_ptr;
  if (0 < source_object->f_32c)
  {
    byte_position = 0;
    scan_ptr = ((void *) source_object) + 0x4a0;
    node = (void *) source_object;
    do
    {
      callee_a875ed_003304e0(scan_ptr);
      node->f_4f8 = gt_fpu_bits(source);
      callee_bdf83c_0033057c(scan_ptr);
      byte_position = byte_position + 1;
      scan_ptr = scan_ptr + 0xf0;
      node = ((void *) node) + 0xf0;
    }
    while (byte_position < source_object->f_32c);
  }
  return;
}
