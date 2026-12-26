/* GT PSP EBOOT 0x001ac4fc - leaf helper */
#include "p2_b06_00.h"
void fn_str_mrendercontext_001ac4fc(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_001ac4fc frame;
  (void) value2;
  if (value3 == 0)
  {
    FUN_001a7370(&frame.slot_18, value2);
    if (frame.slot_18 == 0)
    {
      FUN_00257b7c(gen_str_004a10c4);
    }
    frame.slot_20 = FUN_656a_001a6544(frame.slot_18);
    thunk_FUN_6c6e_00272aac(&frame.slot_1c, &frame.slot_20);
    if (object != (&frame.slot_1c))
    {
      FUN_00257ad8(object, frame.slot_1c);
    }
    FUN_002579ec(&frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_18);
  }
  else
    if (value3 == 1)
  {
    FUN_001a7370(&frame.slot_14, value2);
    FUN_70d5_00165244(&frame.slot_14, value4);
    if (frame.slot_18 == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a10c4, frame.slot_14);
    }
    FUN_0670_001ac284(frame.slot_18, frame.slot_14);
    FUN_002579ec(&frame.slot_14);
    FUN_4202_002579ec(&frame.slot_18);
  }
  return;
}
