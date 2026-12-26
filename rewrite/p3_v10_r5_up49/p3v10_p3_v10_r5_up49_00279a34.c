/* GT PSP EBOOT 0x00279a34 - leaf helper */
#include "p3_v10_r5_up49.h"
void *p3v10_p3_v10_r5_up49_00279a34(void *value, void *value2, s32 *object3, void *value4)
{
  Frame_00279a34 frame;
  s32 state;
  state = FUN_002719bc(value4);
  if (0 < state)
  {
    while (value2 != 0)
    {
      FUN_00279710(frame.slot_30, value2, object3, value4);
      if ((*object3) != 0)
      {
        thunk_FUN_00257a78(value, frame.slot_30);
        FUN_002579ec(frame.slot_30);
        return value;
      }
      value2 = FUN_00278230(value2);
      FUN_002579ec(frame.slot_30);
    }

  }
  thunk_FUN_5384_00257ab8(value, gen_arrs32_004f2ed8);
  return value;
}
