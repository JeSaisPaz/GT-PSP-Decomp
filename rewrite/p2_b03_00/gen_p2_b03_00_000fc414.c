/* GT PSP EBOOT 0x000fc414 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000fc414(s32 value, u32 value2, s32 value3)
{
  Frame_000fc414 frame;
  u32 word;
  if (value3 == 0)
  {
    FUN_003ceb48(frame.slot_50, value + 0xc);
    FUN_00314c3c(frame.slot_50, value2);
    FUN_00314a98(frame.slot_50);
    word = 1;
  }
  else
  {
    FUN_003ceb48(frame.slot_44, value + 0xc);
    FUN_00315814(frame.slot_38, frame.slot_44, value3, 0);
    FUN_00314a98(frame.slot_44);
    if (frame.slot_38[0] == 0)
    {
      FUN_70d5_00314a98(frame.slot_38, value2);
      word = 0;
    }
    else
    {
      FUN_77e4_00314c3c(frame.slot_38, value2);
      FUN_00314a98(frame.slot_38);
      word = 1;
    }
  }
  return word;
}
