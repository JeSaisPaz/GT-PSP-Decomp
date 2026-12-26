/* GT PSP EBOOT 0x001dc550 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc550(Arg0Object_658ea8 *value, s32 value2, Arg2Object_0e669a *object3)
{
  Arg0Object_658ea8 *entry = (Arg0Object_658ea8 *) (((u8 *) (((void *) value) + (value2 * 8))) + 0x1e0);
  entry->f32_8 = object3->f32_0;
  entry->f32_c = object3->f32_4;
  FUN_001dc0e4(value);
  return;
}
