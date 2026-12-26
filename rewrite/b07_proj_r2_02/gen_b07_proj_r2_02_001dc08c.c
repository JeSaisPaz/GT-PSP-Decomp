/* GT PSP EBOOT 0x001dc08c - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001dc08c(Arg0Object_564626 *value, u32 *object2)
{
  Frame_001dc08c frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_0048941c);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  value->u32_1b0 = (value->u32_1b0 & 0xfffffdff) | ((result & 1) << 9);
  return result;
}
