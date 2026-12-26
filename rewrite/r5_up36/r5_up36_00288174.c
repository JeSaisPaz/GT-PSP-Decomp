/* GT PSP EBOOT 0x00288174 - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up36_00288174(GenObj_up36_arg0_e62c93 *source)
{
  u8 *scan_ptr;
  scan_ptr = GT_LOAD_P(void, source->f_18_ptr1);
  if ((((void *) source) + 0x20) != (scan_ptr + (-4)))
  {
    callee_421647_00257ad8(((void *) source) + 0x20, *((u32 *) (scan_ptr + (-4))));
    scan_ptr = GT_LOAD_P(void, source->f_18_ptr1);
  }
  GT_STORE_P(source->f_18 , scan_ptr + (-4));
  callee_1b47d3_002579ec(scan_ptr + (-4));
  return;
}
