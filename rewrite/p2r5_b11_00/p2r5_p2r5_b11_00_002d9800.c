/* GT PSP EBOOT 0x002d9800 - leaf helper */
#include "p2r5_b11_00.h"
u32 p2r5_p2r5_b11_00_002d9800(u32 value, u32 value2)
{
  Frame_002d9800 frame;
  void *cursor;
  frame.slot_1c[0] = 0xffffffff;
  if ((((u32) (0 < ((s32) gen_data_0053c668))) & ((~value) >> 0x1f)) != 0)
  {
    cursor = fn_sgxres_9ec7_002d7278(value, 0);
    if ((cursor != 0) && ((cursor = FUN_002d96fc(cursor + 0x78, value2, &frame.slot_20, frame.slot_1c), cursor != 0)))
      goto label_1;
  }
  if ((((s32) gen_data_0053c66c) < 1) || ((cursor = FUN_002d96fc(gen_arrs32_0053c654, value2, &frame.slot_20, frame.slot_1c), cursor == 0)))
  {
    if (((s32) frame.slot_1c[0]) < 0)
    {
      return 0x80;
    }
    return frame.slot_1c[0];
  }
  label_1:
  return (u32) (*((u8 *) (cursor + frame.slot_20)));

}
