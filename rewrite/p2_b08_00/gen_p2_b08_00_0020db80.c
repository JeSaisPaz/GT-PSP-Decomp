/* GT PSP EBOOT 0x0020db80 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020db80(void *value, u32 value2, u32 value3)
{
  Frame_0020db80 frame;
  u32 result;
  result = FUN_2dd3_00257c20(0x24, 4);
  FUN_0020d780(gt_ptr_from_u32(result), value2, value3);
  frame.slot_30[0] = result;
  thunk_FUN_00257ab8(value, frame.slot_30);
  return;
}
