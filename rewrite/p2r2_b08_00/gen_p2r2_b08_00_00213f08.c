/* GT PSP EBOOT 0x00213f08 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213f08(Arg0Object_8e7798 *object, u32 value2)
{
  Frame_00213f08 frame;
  LocalView_p2r2_b08_00_00213f08_tmp *object_ptr;
  if ((0.0f < ((float) object->f32_4)) || (0.0f < ((float) object->f32_8)))
  {
    object_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_00213f08_tmp, object->ptr_0);
    if (object_ptr->s8_4 == '\0')
    {
      object->f32_4 = GenAddF((float) object->f32_4, gt_fpu_cvt_s_w(((s32) gt_fpu_bits(object->f32_c) - 1) * object_ptr->s32_8));
    }
    else
    {
      object->f32_4 = GenAddF(GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object->f32_c)), object_ptr->f32_10), gt_fpu_cvt_s_w(((s32) gt_fpu_bits(object->f32_c) - 1) * object_ptr->s32_8));
    }
    FUN_00213ebc(object, value2, &frame.slot_20, &frame.slot_1c, &frame.slot_18, &frame.slot_14);
    object->f32_4 = GenAddF((float) object->f32_4, (float) (frame.slot_20 + frame.slot_1c));
    object->f32_8 = GenAddF((float) object->f32_8, (float) (frame.slot_18 + frame.slot_14));
  }
  return;
}
