/* GT PSP EBOOT 0x001dd1a4 - leaf helper */
#include "g2m_b07.h"
void fn_str_mimageface_001dd1a4(u32 value, u32 value2, s32 value3, Arg3Object_7a24d8 *object4)
{
  Frame_001dd1a4 frame;
  s32 result;
  LocalView_g2m_b07_001dd1a4_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001dd104(frame.slot_30, gt_ptr_from_u32(value2));
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001dd1a4_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3770);
    }
    frame.slot_30[2] = gt_fpu_bits(GT_LOAD_FN(Vcall_001dd1a4_1, GT_LOAD_P(Vtable_001dd1a4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    result = frame.slot_30[0];
    frame.slot_24 = 0x3f800000;
    frame.slot_30[1] = 0;
    frame.slot_20 = frame.slot_30[2];
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    FUN_001dc550(result, 0, (s32 *) (((u8 *) frame.slot_30) + 4));
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    FUN_cdbf_001dc550(frame.slot_30[0], 1, &frame.slot_24);
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
