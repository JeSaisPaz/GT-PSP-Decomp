/* GT PSP EBOOT 0x00114d88 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00114d88(u32 value, Arg1Object_168559 *value2, Arg2Object_012c98 *object3)
{
  float value_f;
  float scale_f;
  (void) value;
  value2->u32_9c = 0;
  if (0.0f < ((float) object3->f32_10))
  {
    value2->u32_9c = 0x4000;
  }
  if (0.0f < ((float) object3->f32_c))
  {
    value2->u32_9c = value2->u32_9c | 0x2000;
    scale_f = (float) object3->f32_24;
  }
  else
  {
    scale_f = (float) object3->f32_24;
  }
  if (0.0f < scale_f)
  {
    value2->u32_9c = value2->u32_9c | 0x1000;
    value_f = GenBitsF32((u32) object3->u32_0);
  }
  else
  {
    value_f = GenBitsF32((u32) object3->u32_0);
  }
  if ((gt_fpu_bits(value_f) & 0x2000) != 0)
  {
    value2->u32_9c = value2->u32_9c | 0x100;
    value_f = GenBitsF32((u32) object3->u32_0);
  }
  if ((gt_fpu_bits(value_f) & 0x4000) != 0)
  {
    value2->u32_9c = value2->u32_9c | 0x200;
    value_f = GenBitsF32((u32) object3->u32_0);
  }
  if ((gt_fpu_bits(value_f) & 0x8000) != 0)
  {
    value2->u32_9c = value2->u32_9c | 0x400;
  }
  scale_f = gen_fdata_00486884;
  value2->f32_80 = GenBitsF32((u32) gt_fpu_trunc_w(GenMulF((float) object3->f32_1c, gen_fdata_00486884)));
  if (((float) object3->f32_1c) < 1.0f)
  {
    value2->f32_80 = GenBitsF32((u32) gt_fpu_trunc_w(GenMulF(scale_f, 8.0f)));
    value_f = object3->f32_18;
  }
  else
  {
    value_f = object3->f32_18;
  }
  value2->f32_b4 = value_f;
  value2->f32_b8 = object3->f32_14;
  value2->f32_94 = object3->f32_20;
  return;
}
