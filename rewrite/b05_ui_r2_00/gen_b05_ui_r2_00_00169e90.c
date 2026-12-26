/* GT PSP EBOOT 0x00169e90 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00169e90(u32 *object, u32 value2, s32 value3, void *value4)
{
  Frame_00169e90 frame;
  if (value3 == 0)
  {
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    frame.slot_18 = 0;
    frame.slot_14 = 0;
    FUN_00165244(frame.slot_38, gt_ptr_from_u32(value2));
    if (frame.slot_38[0] == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_70f2_00165b98(frame.slot_38[0], &frame.slot_20, &frame.slot_1c, &frame.slot_18, &frame.slot_14);
    FUN_4202_002579ec(frame.slot_38);
    frame.slot_30 = frame.slot_20;
    frame.slot_2c = frame.slot_1c;
    frame.slot_28 = frame.slot_18;
    frame.slot_24 = frame.slot_14;
    FUN_003e5708(&frame.slot_3c, &frame.slot_30);
    if (object != (&frame.slot_3c))
    {
      FUN_70d5_00257ad8(object, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
  }
  else
    if (value3 == 1)
  {
    FUN_003e5114(&frame.slot_20, value4);
    FUN_70d5_00165244(&frame.slot_40, value2);
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_9872_00165d2c(frame.slot_40, &frame.slot_20, &frame.slot_1c, &frame.slot_18, &frame.slot_14);
    FUN_4202_002579ec(&frame.slot_40);
  }
  return;
}
