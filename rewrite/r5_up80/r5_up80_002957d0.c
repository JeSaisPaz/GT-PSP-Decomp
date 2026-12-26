/* GT PSP EBOOT 0x002957d0 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_002957d0(GenObj_up80_arg0_23e5b5 *source, void *input)
{
  s32 status;
  s32 byte_position;
  s32 slot;
  s32 stride;
  stride = source->f_18;
  slot = source->f_14;
  if (slot == stride)
  {
    return;
  }
  status = (stride - slot) >> 2;
  byte_position = 0;
  if (status != 1)
  {
    do
    {
      status = status >> 1;
      byte_position = byte_position + 1;
    }
    while (status != 1);
    byte_position = byte_position * 2;
  }
  callee_0042af40(slot, stride, byte_position, input);
  callee_0042a8f4(slot, stride, input);
  return;
}
