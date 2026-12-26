/* GT PSP EBOOT 0x001bbb70 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bbb70(Arg0Object_1ccc69 *value, u32 value2)
{
  Frame_001bbb70 frame;
  FUN_001dc288(value, value2);
  FUN_003304e0(((void *) value) + 0x2b0);
  if (value->s32_264 == 0)
  {
    fn_str_mmoviepsp_001c1680(frame.slot_20, ((void *) value) + 0x22c);
    if (((void *) (&value->s32_264)) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(&value->s32_264, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  return FUN_0033057c(((void *) value) + 0x2b0);
}
