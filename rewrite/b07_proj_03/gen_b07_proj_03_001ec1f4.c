/* GT PSP EBOOT 0x001ec1f4 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ec1f4(Arg1Object_feaaa7 *value, Arg1Object_feaaa7 *value2)
{
  u8 *value2_bytes = (u8 *) value2;
  Frame_001ec1f4 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  thunk_FUN_d970_00257ab8(frame.slot_2c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x240) != frame.slot_2c)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0x240, frame.slot_2c[0]);
  }
  FUN_002579ec(frame.slot_2c);
  thunk_FUN_d970_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x244) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x244, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  FUN_001ddf4c(value, value2);
  if (value2 != 0)
  {
    scale_f = GenBitsF32((u32) value2->u32_230);
    value_f = GenBitsF32((u32) value2->u32_22c);
    value->f32_234 = value2->f32_234;
    value->u32_230 = gt_fpu_bits(scale_f);
    value->u32_22c = gt_fpu_bits(value_f);
    FUN_6c6e_003815e0(((void *) value) + 0x238, ((void *) value2) + 0x238);
    FUN_6c6e_003815e0((Arg1Object_feaaa7 *) (((u8 *) value) + 0x23c), (Arg1Object_feaaa7 *) (value2_bytes + 0x23c));
    value_f = value2->f32_24c;
    ratio_f = value2->f32_250;
    scale_f = value2->f32_254;
    value->f32_248 = value2->f32_248;
    value->f32_24c = value_f;
    value->f32_250 = ratio_f;
    value->f32_254 = scale_f;
    FUN_001e9a30(value, (Arg1Object_feaaa7 *) (value2_bytes + 0x264));
  }
  return;
}
