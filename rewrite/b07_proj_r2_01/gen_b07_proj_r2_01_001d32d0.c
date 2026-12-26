/* GT PSP EBOOT 0x001d32d0 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d32d0(Arg0Object_330d96 *value, s32 value2)
{
  u32 word;
  value->f32_18 = GenBitsF32(*((u32 *) (((u8 *) gen_arru32_004da8d0) + (value2 * 0xc))));
  word = *((u32 *) (((u8 *) gen_arru32_004da8d4) + (value2 * 0xc)));
  value->s32_4 = value2;
  value->f32_1c = GenBitsF32((u32) word);
  return;
}
