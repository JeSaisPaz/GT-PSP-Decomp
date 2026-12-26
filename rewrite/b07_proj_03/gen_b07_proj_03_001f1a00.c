/* GT PSP EBOOT 0x001f1a00 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f1a00(void *value, u32 value2, u32 value3)
{
  Frame_001f1a00 frame;
  u32 result;
  result = FUN_2dd3_00257c20(0x24, 4);
  FUN_001f1918(result, value2, value3);
  frame.slot_30[0] = result;
  thunk_FUN_00257ab8(value, frame.slot_30);
  return;
}
