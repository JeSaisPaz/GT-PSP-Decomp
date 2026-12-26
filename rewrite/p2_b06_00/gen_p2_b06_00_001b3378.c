/* GT PSP EBOOT 0x001b3378 - leaf helper */
#include "p2_b06_00.h"
float gen_p2_b06_00_001b3378(Arg0Object_75c289 *value)
{
  Frame_001b3378 frame;
  float width_f;
  s32 state;
  LocalView_p2_b06_00_001b3378_tmp2 *object_ptr;
  u32 *aux_ptr;
  s32 offset;
  float value_f;
  FUN_fixd4771b_00209048(GT_LOAD_P(LocalView_p2_b06_00_001b3378_tmp2, value->ptr_124), 0, 0, &frame.slot_48, &frame.slot_44);
  FUN_91ba_0016635c(value, 0, 0, frame.slot_40, 0);
  width_f = frame.slot_40[0];
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_00_001b3378_tmp2, value->ptr_124)->voidptr_f4);
  value_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_48));
  if (object_ptr != 0)
  {
    offset = 0;
    do
    {
      if ((object_ptr->u32_e0 & 0x1000) == 0)
      {
        FUN_e98c_00166824(object_ptr, 1);
        FUN_001623bc(object_ptr, 1);
        frame.slot_40[0] = width_f;
        FUN_91ba_001669c4(object_ptr, 0, 0, frame.slot_40, 0);
        frame.slot_40[0] = width_f;
        FUN_ea52_00162e24(object_ptr, frame.slot_40, 0);
        if ((value->u32_e0 & 0x800000) != 0)
        {
          if ((object_ptr->u32_e0 & 0x800000) == 0)
          {
            object_ptr->u32_e0 = object_ptr->u32_e0 | 0x800000;
            FUN_00381eb8(&frame.slot_4c, gen_arru8_00488974, frame.slot_4f);
            FUN_00164f90(object_ptr, &frame.slot_4c);
            aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
            if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
            {
              FUN_0038142c(aux_ptr, &frame.slot_50);
            }
          }
        }
        if (0 < offset)
        {
          value_f = GenAddF(value_f, gt_fpu_cvt_s_w(GT_LOAD_P(LocalView_p2_b06_00_001b3378_tmp2, value->ptr_124)->s32_128));
        }
        frame.slot_40[0] = value_f;
        FUN_e7d5_001669c4(object_ptr, 0, frame.slot_40, 0, 0);
        FUN_a67a_0016635c(object_ptr, 0, 0, 0, frame.slot_40);
        offset = offset + 1;
        value_f = GenAddF(value_f, frame.slot_40[0]);
      }
      object_ptr = FUN_91c7_00164a38(object_ptr);
    }
    while (object_ptr != 0);
  }
  return GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_44)), value_f);
}
