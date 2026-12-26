/* GT PSP EBOOT 0x001fdffc - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcomposite_001fdffc(u32 value, u32 value2, s32 value3, Arg3Object_dd0594 *object4)
{
  Frame_001fdffc frame;
  u32 result;
  s32 word;
  LocalView_b07_proj_04_001fdffc_ptr *object_ptr;
  float value_f;
  float scale_f;
  (void) value;
  if (2 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fdffc_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4b0c);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(Vcall_001fdffc_1, GT_LOAD_P(Vtable_001fdffc_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fdffc_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4b0c);
    }
    value_f = GT_LOAD_FN(Vcall_001fdffc_1_f, GT_LOAD_P(Vtable_001fdffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fdffc_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4b0c);
    }
    scale_f = GT_LOAD_FN(Vcall_001fdffc_1_f, GT_LOAD_P(Vtable_001fdffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    FUN_70d5_001fd338(frame.slot_40, value2);
    if (frame.slot_40[0] == 0)
    {
      FUN_650c_00257b7c(gen_str_004a4b14);
    }
    FUN_001fdc8c(value_f, scale_f, frame.slot_40[0], 1, result);
    FUN_4202_002579ec(frame.slot_40);
  }
  return;
}
