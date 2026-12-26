/* GT PSP EBOOT 0x0020b938 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020b938(Arg0Object_533db7 *value, u32 *object2)
{
  Frame_0020b938 frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_0048a004);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  value->u32_60 = (value->u32_60 & 0xff0fffff) | ((result & 0xf) << 0x14);
  return result;
}
