/* GT PSP EBOOT 0x0017c0e8 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017c0e8(void *value, u32 value2, s32 value3, u32 *object4)
{
  Frame_0017c0e8 frame;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c0e8_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    if (((LocalView_p2r2_b05_00_NestedView_0017c0e8_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c0e8_1, frame.slot_1c[0])) + 0x1f4)) != value)
    {
      FUN_56a5_00257ad8(value, GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c0e8_1, frame.slot_1c[0])->u32_1f4);
    }
    FUN_002579ec(frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (GT_LOAD_P(u8, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    if (object4 != ((void *) (GT_LOAD_P(u8, frame.slot_20) + 500)))
    {
      FUN_8cdc_00257ad8(GT_LOAD_P(u8, frame.slot_20) + 500, *object4);
    }
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
