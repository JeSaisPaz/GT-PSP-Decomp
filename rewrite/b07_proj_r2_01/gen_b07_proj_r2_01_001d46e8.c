/* GT PSP EBOOT 0x001d46e8 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d46e8(Arg0Object_79bda2 *value, u32 *object2)
{
  Frame_001d46e8 frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_00489174);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  value->u32_7c = result;
  return result;
}
