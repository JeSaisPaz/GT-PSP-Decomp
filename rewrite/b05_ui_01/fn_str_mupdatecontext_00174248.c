/* GT PSP EBOOT 0x00174248 - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mupdatecontext_00174248(u32 value, u32 value2, s32 value3, Arg3Object_5ea7e8 *object4)
{
  Frame_00174248 frame;
  s32 word;
  LocalView_b05_ui_01_00174248_ptr *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  (void) value;
  (void) value2;
  FUN_00174000(frame.slot_30, gt_ptr_from_u32(value2));
  if (3 < value3)
  {
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174248_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174248_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00174248_1, GT_LOAD_P(Vtable_00174248_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174248_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_00174248_1, GT_LOAD_P(Vtable_00174248_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174248_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_00174248_1, GT_LOAD_P(Vtable_00174248_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174248_ptr, object4->ptr_c);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    status_value = gt_fpu_bits(GT_LOAD_FN(Vcall_00174248_1, GT_LOAD_P(Vtable_00174248_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    FUN_001732e0(gt_fpu_from_bits(result), gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), gt_fpu_from_bits(status_value), frame.slot_30[0]);
  }
  return FUN_4202_002579ec(frame.slot_30);
}
