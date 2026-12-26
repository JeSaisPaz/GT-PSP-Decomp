/* GT PSP EBOOT 0x001dd3fc - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mimageface_001dd3fc(u32 value, u32 value2, s32 value3, Arg3Object_73df88 *object4)
{
  Frame_001dd3fc frame;
  s32 result;
  LocalView_b07_proj_r2_02_001dd3fc_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001dd104(&frame.slot_30, gt_ptr_from_u32(value2));
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001dd3fc_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3770);
    }
    frame.slot_2c = gt_fpu_bits(GT_LOAD_FN(Vcall_001dd3fc_1, GT_LOAD_P(Vtable_001dd3fc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    result = frame.slot_30;
    frame.slot_20 = 0x3f800000;
    frame.slot_28 = 0;
    frame.slot_24 = frame.slot_2c;
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    FUN_cdbf_001dc550(result, 1, &frame.slot_2c);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    FUN_f6ef_001dc550(frame.slot_30, 2, &frame.slot_24);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
