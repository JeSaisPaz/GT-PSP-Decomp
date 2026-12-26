/* GT PSP EBOOT 0x001dd674 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001dd674(void *value, Arg1Object_564626 *value2)
{
  Frame_001dd674 frame;
  u32 result;
  FUN_0031c920(frame.slot_1c, gen_arru8_0048941c);
  result = FUN_0031c968(frame.slot_1c, (value2->u32_1b0 & 0x3ff) >> 9);
  FUN_bf3f_00381eb8(value, result, frame.slot_20);
  return value;
}
