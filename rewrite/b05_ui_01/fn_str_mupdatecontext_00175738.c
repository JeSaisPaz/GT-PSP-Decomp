/* GT PSP EBOOT 0x00175738 - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mupdatecontext_00175738(u32 *object, void *object2)
{
  Frame_00175738 frame;
  u32 result;
  FUN_00174000(&frame.slot_20, object2);
  if (frame.slot_20 == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
  }
  result = FUN_00173760(frame.slot_20);
  FUN_00281b1c(frame.slot_1c, result);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_4202_002579ec(&frame.slot_20);
}
