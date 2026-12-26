/* GT PSP EBOOT 0x001d3580 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d3580(u32 value, u32 *object2)
{
  Frame_001d3580 frame;
  u32 result;
  FUN_0031c920(frame.slot_20, gen_arru8_00488fe8);
  result = FUN_0031ca54(frame.slot_20, *object2, 0);
  FUN_001d32d0(value, result);
  return;
}
