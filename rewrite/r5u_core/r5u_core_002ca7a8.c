/* GT PSP EBOOT 0x002ca7a8 - feed the mpeg ring buffer and step the channel slots */
#include "r5u_core.h"

void r5u_core_002ca7a8(R5uObj_002ca7a8_value *value)
{
  s32 available;
  s32 offset;
  s32 i;
  u8 *slot;
  available = sceMpegRingbufferAvailableSize((u8 *) value + 0x1c0);
  if (available != 0)
  {
    available = sceMpegRingbufferPut((u8 *) value + 0x1c0, available, available);
    if ((available < 0) || (available == 0))
    {
      r5u_callee_002ca768(value);
      return;
    }
    if (value->f_328 < 1)
    {
      available = value->f_32c;
    }
    else
    {
      offset = 0;
      slot = (u8 *) value + 0x334;
      do
      {
        r5u_callee_002c94f0(value, slot);
        offset = offset + 1;
        slot = slot + 0xec;
      }
      while (offset < value->f_328);
      available = value->f_32c;
    }
    if (0 < available)
    {
      i = 0;
      slot = (u8 *) value + 0x420;
      do
      {
        r5u_callee_002c98b4(value, slot);
        i = i + 1;
        slot = slot + 0xf0;
      }
      while (i < value->f_32c);
    }
  }
  return;
}
