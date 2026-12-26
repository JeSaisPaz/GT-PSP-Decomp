/* GT PSP EBOOT 0x0018282c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_0018282c(u32 value, s32 value2)
{
  s32 state;
  if (value2 == 0)
  {
    do
    {
      state = FUN_001825dc(value);
    }
    while (state != 0x7b);
    value2 = 1;
  }
  else
    if (value2 < 1)
  {
    return;
  }
  do
  {
    state = FUN_001825dc(value);
    if (state == 0x7b)
    {
      value2 = value2 + 1;
    }
    else
    {
      value2 = value2 - ((u32) (state == 0x7d));
    }
  }
  while (0 < value2);
  return;
}
