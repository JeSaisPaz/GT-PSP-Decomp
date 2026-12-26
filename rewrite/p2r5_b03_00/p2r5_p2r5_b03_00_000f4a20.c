/* GT PSP EBOOT 0x000f4a20 - leaf helper */
#include "p2r5_b03_00.h"
void p2r5_p2r5_b03_00_000f4a20(void *value, u32 value2)
{
  u32 *aux_ptr;
  if ((-1) < ((s32) value2))
  {
    aux_ptr = (((((s32) value2) >> 5) * 4) + value) + 0x2c;
    if (((s32) value2) < 4)
    {
      *aux_ptr = (*aux_ptr) | (1 << (value2 & 0x1f));
    }
  }
  return;
}
