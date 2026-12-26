/* GT PSP EBOOT 0x0042ce0c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042ce0c(void *value, s32 value2, void *value3)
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
        gen_callee2_00384f44(value, value3);
      }
      value = ((void *) value) + 4;
    }
    while (value2 != offset);
  }
  return;
}
