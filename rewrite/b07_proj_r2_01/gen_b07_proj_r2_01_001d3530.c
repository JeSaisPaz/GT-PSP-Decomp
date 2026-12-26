/* GT PSP EBOOT 0x001d3530 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d3530(Arg0Object_1db263 *value, u32 *object2)
{
  Frame_001d3530 frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_00488fd8);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  value->u32_8 = result;
  return result;
}
