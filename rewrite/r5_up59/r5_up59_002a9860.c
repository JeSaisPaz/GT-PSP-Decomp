/* GT PSP EBOOT 0x002a9860 - leaf helper */
#include "r5_up59.h"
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

void r5_up59_002a9860(s32 source)
{
  s32 byte_position;
  callee_aba6d8_002a97a0(source);
  if (source != 0)
  {
    byte_position = 0x800;
    source = source + 0x7ff0;
    do
    {
      callee_981961_002579ec(source + 0xc);
      byte_position = byte_position + (-1);
      callee_944dae_00265d68(source + 8);
      source = source + (-0x10);
    }
    while (byte_position != 0);
  }
  return;
}
