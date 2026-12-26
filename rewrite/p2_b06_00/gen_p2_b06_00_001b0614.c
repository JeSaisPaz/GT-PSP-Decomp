/* GT PSP EBOOT 0x001b0614 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b0614(u32 value, u32 value2, void *value3)
{
  Frame_001b0614 frame;
  u32 result;
  s32 offset;
  result = FUN_00277db0(value2);
  FUN_d690_00381eb8(&frame.slot_28, result, &frame.slot_2d);
  FUN_00384f44(&frame.slot_24, &frame.slot_28);
  fn_str_basic_string_append_003ead1c(&frame.slot_24, gen_arru8_004a173c, 2);
  offset = thunk_FUN_dcc1_001b95d4(value3);
  FUN_70d5_00384f44(&frame.slot_2c, offset + 0x130);
  FUN_00385124(value, &frame.slot_24, &frame.slot_2c);
  if ((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0)
  {
    offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff);
    if (offset < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_2e);
    }
  }
  if ((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0)
  {
    offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff);
    if (offset < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), &frame.slot_2f);
    }
  }
  if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
  }
  return value;
}
