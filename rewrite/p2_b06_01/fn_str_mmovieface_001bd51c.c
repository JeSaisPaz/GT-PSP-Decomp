/* GT PSP EBOOT 0x001bd51c - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bd51c(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001bd51c frame;
  u32 result;
  (void) value;
  (void) value2;
  if (1 < value3)
  {
    FUN_1eba_001bae4c(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_2c, value4);
    FUN_00268410(frame.slot_28, value4 + 4);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    if (frame.slot_28[0] == 0)
    {
      FUN_00257b7c(gen_str_004a20dc);
    }
    result = FUN_00267ffc(frame.slot_28[0]);
    FUN_001bd440(frame.slot_30, frame.slot_2c, result);
    FUN_4202_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
