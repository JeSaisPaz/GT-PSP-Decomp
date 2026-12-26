/* GT PSP EBOOT 0x001bb978 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bb978(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001bb978 frame;
  u32 result;
  u32 call_result;
  (void) value;
  if (1 < value3)
  {
    FUN_00281940(&frame.slot_2c, value4);
    FUN_00281940(frame.slot_28, value4 + 4);
    FUN_001bae4c(&frame.slot_30, value2);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_arru8_004a1eac);
    }
    result = FUN_002815e8(frame.slot_2c);
    if (frame.slot_28[0] == 0)
    {
      FUN_00257b7c(gen_arru8_004a1eac);
    }
    call_result = FUN_6e44_002815e8(frame.slot_28[0]);
    FUN_001bb6c0(frame.slot_30, result, call_result);
    FUN_4202_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_28);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  return;
}
