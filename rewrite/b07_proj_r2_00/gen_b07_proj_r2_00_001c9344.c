/* GT PSP EBOOT 0x001c9344 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c9344(Arg0Object_30b5b8 *value, u32 *object2)
{
  Frame_001c9344 frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_00488cc4);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  value->u32_14c = (value->u32_14c & 0xffffffbf) | ((result & 1) << 6);
  return result;
}
