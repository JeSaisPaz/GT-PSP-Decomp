/* GT PSP EBOOT 0x002c8f90 - leaf helper */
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

void r5_up110_002c8f90(GenObj_up110_arg0_4069bd *source, s32 input, void *target, s32 payload)
{
  s32 byte_position;
  if (target != 0)
  {
    callee_00332018(target, 0, input * payload);
  }
  if (input != 0)
  {
    byte_position = 0;
    do
    {
      byte_position = byte_position + 1;
      source->f_2004 = 0;
      source = ((void *) source) + 0x2008;
    }
    while (input != byte_position);
  }
  return;
}
