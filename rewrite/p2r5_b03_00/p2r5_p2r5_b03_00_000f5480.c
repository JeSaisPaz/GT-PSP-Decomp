/* GT PSP EBOOT 0x000f5480 - leaf helper */
#include "p2r5_b03_00.h"
void p2r5_p2r5_b03_00_000f5480(void *value, s32 value2, u32 value3, s32 value4)
{
  s8 state;
  u32 *aux_ptr;
  LocalView_p2r5_b03_00_000f5480_tmp *object_ptr;
  aux_ptr = (((((s32) value3) >> 5) * 4) + value) + 0x2c;
  object_ptr = value3 + value;
  *((s32 *) (((((value3 * 2) + value4) * 4) + value) + 4)) = value2;
  if (value2 != 0)
  {
    *aux_ptr = (*aux_ptr) & (~(1 << (value3 & 0x1f)));
    return;
  }
  if ((-1) < ((s32) value3))
  {
    aux_ptr = (((((s32) value3) >> 5) * 4) + value) + 0x2c;
    if (((s32) value3) < 4)
    {
      *aux_ptr = (*aux_ptr) | (1 << (value3 & 0x1f));
    }
  }
  if (value4 == object_ptr->s8_24)
  {
    object_ptr->u8_24 = 0xff;
    state = object_ptr->s8_28;
  }
  else
  {
    state = object_ptr->s8_28;
  }
  if (value4 == state)
  {
    object_ptr->u8_28 = 0xff;
  }
  return;
}
