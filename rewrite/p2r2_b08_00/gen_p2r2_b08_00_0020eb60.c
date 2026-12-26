/* GT PSP EBOOT 0x0020eb60 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020eb60(Arg0Object_6208b6 *value)
{
  Frame_0020eb60 frame;
  s32 state;
  s32 status;
  FUN_002c8b50(((void *) value) + 0x240, 0, &frame.slot_20, frame.slot_1c);
  status = value->s32_148;
  state = FUN_002157f0(((void *) value) + 0x140);
  if (status == 0)
  {
    value->f32_1b4 = GenBitsF32((u32) 0x3f800000);
  }
  else
  {
    if (state != 0)
    {
      value->f32_1b0 = GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_20)), 0.001953125f);
      value->f32_1b4 = GenMulF(gt_fpu_cvt_s_w(frame.slot_1c[0]), 0.001953125f);
      goto label_1;
    }
    value->f32_1b4 = GenBitsF32((u32) 0x3f800000);
  }
  value->f32_1b0 = GenBitsF32((u32) 0x3f800000);
  label_1:
  FUN_002c8b98(((void *) value) + 0x240, 0);

  FUN_0020e8e0(((void *) value) + 0x1e0, 0x3e9, 30000);
  FUN_0020e8e0(((void *) value) + 0x1cc, 0x3e9, 60000);
  return;
}
