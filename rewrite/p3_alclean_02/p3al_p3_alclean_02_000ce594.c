/* GT PSP EBOOT 0x000ce594 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000ce594(void *value, u32 value2, u32 *object3)
{
  Frame_000ce594 frame;
  void *aux_ptr;
  s32 offset;
  void *temp_ptr;
  frame.slot_34 = 0xffffffff;
  frame.slot_2c = 0;
  frame.slot_30 = value2;
  FUN_000cddac(value + 0x22c, &frame.slot_34);
  if (object3 == 0)
  {
    offset = 0;
    temp_ptr = value + 0x238;
    do
    {
      offset = offset + 1;
      FUN_000cdd90(temp_ptr);
      temp_ptr = ((u8 *) temp_ptr) + 0xc;
    }
    while (offset != 0x10);
  }
  else
  {
    offset = 0;
    frame.slot_3c = *object3;
    temp_ptr = value + 0x238;
    while (1)
    {
      offset = offset + 1;
      object3 = (u32 *) (((u8 *) object3) + 4);
      frame.slot_40 = 0xffffffff;
      frame.slot_38 = 0;
      FUN_000cddac(temp_ptr, &frame.slot_40);
      if (offset == 0x10)
        break;
      frame.slot_3c = *object3;
      temp_ptr = ((u8 *) temp_ptr) + 0xc;
    }

  }
  FUN_000cdd90(value + 0x2f8);
  return;
}
