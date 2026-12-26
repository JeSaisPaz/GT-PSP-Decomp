/* GT PSP EBOOT 0x00381a28 - leaf helper */
#include "gen_bulk2_33_k.h"

void gen_33_k_00381a28(void *value, s32 value2, void *value3)
{
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (value != 0)
      {
        gen_callee_00272abc(value, value3);
      }
      value = ((void *) value) + 4;
    }
    while (value2 != offset);
  }
  return;
}
