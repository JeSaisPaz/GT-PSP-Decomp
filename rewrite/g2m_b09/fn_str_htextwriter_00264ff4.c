/* GT PSP EBOOT 0x00264ff4 - leaf helper */
#include "g2m_b09.h"
void fn_str_htextwriter_00264ff4(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_00264ff4 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_00264f54(frame.slot_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(u8, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ac41c);
    }
    FUN_0026de70(&frame.slot_20, value4);
    if (((void *) (GT_LOAD_P(u8, frame.slot_1c[0]) + 0x14)) != (&frame.slot_20))
    {
      FUN_70d5_00257ad8(GT_LOAD_P(u8, frame.slot_1c[0]) + 0x14, frame.slot_20);
    }
    FUN_002579ec(&frame.slot_20);
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
