/* GT PSP EBOOT 0x00175820 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_00175820(u32 *object, u32 value2, s32 value3, void *value4)
{
  Frame_00175820 frame;
  u32 result;
  (void) value2;
  if (0 < value3)
  {
    FUN_00174000(&frame.slot_30, gt_ptr_from_u32(value2));
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
    }
    result = FUN_001757c0(frame.slot_30, value4);
    FUN_00281b1c(frame.slot_2c, result);
    if (object != frame.slot_2c)
    {
      FUN_8cdc_00257ad8(object, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
