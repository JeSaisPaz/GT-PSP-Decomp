/* GT PSP EBOOT 0x001fc8bc - leaf helper */
#include "b07_proj_04.h"
s32 gen_b07_proj_04_001fc8bc(void *object1)
{
  s32 state;
  s32 offset;
  offset = 0;
  state = FUN_001fc85c(object1);
  if (state == 0)
  {
    offset = 0;
  }
  else
  {
    do
    {
      state = FUN_00164e70(state);
      offset = offset + 1;
    }
    while (state != 0);
  }
  return offset;
}
