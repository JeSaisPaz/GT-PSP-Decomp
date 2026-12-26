/* GT PSP EBOOT 0x002c91f8 - leaf helper */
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

void r5_up111_002c91f8(GenObj_up111_arg0_e0693a *source)
{
  GenObj_up111_002c91f8_tmp2 *node;
  s32 byte_position;
  u8 *scan_ptr;
  if (0 < source->f_32c)
  {
    byte_position = 0;
    scan_ptr = ((void *) source) + 0x4a0;
    node = (void *) source;
    do
    {
      callee_a875ed_003304e0(scan_ptr);
      node->f_4fc = 0xbd4ccccd;
      callee_bdf83c_0033057c(scan_ptr);
      byte_position = byte_position + 1;
      scan_ptr = scan_ptr + 0xf0;
      node = ((void *) node) + 0xf0;
    }
    while (byte_position < source->f_32c);
  }
  return;
}
