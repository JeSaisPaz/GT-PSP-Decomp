/* GT PSP EBOOT 0x001dc0e4 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc0e4(Arg0Object_2559a5 *value)
{
  u32 word;
  s32 data_word;
  if ((((1.1920929e-07f <= GenAbsF(GenSubF(value->f32_1e8, value->f32_200))) || ((data_word = 1, 1.1920929e-07f <= GenAbsF(GenSubF(value->f32_1ec, value->f32_1f4))))) || (1.1920929e-07f <= GenAbsF(GenSubF(value->f32_1f0, value->f32_1f8)))) || (1.1920929e-07f <= GenAbsF(GenSubF(value->f32_1fc, value->f32_204))))
  {
    data_word = 0;
    word = value->u32_1b0;
  }
  else
  {
    word = value->u32_1b0;
  }
  value->u32_1b0 = (word & 0xffffffbf) | (data_word << 6);
  return;
}
