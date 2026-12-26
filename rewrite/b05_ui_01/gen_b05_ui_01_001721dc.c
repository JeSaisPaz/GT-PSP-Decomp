/* GT PSP EBOOT 0x001721dc - leaf helper */
#include "b05_ui_01.h"
Arg0Object_0e669a *gen_b05_ui_01_001721dc(Arg0Object_0e669a *object, Arg1Object_2e7647 *object2)
{
  Frame_001721dc frame;
  LocalView_b05_ui_01_001721dc_ptr *object_ptr;
  u32 result;
  u32 call_result;
  object_ptr = GT_LOAD_P(LocalView_b05_ui_01_001721dc_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049edd8);
  }
  GT_LOAD_FN(Vcall_001721dc_2, GT_LOAD_P(Vtable_001721dc_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_3c, object_ptr, 0);
  if (GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj1, frame.slot_3c[0]) == 0)
  {
    FUN_00257b7c(gen_str_0049edd8);
  }
  result = gt_fpu_bits(GT_LOAD_FN(Vcall_001721dc_1_f, GT_LOAD_P(Vtable_001721dc_obj1, GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj1, frame.slot_3c[0])->ptr_0)->ptr_54)(GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj1, frame.slot_3c[0])));
  object_ptr = GT_LOAD_P(LocalView_b05_ui_01_001721dc_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049edd8);
  }
  GT_LOAD_FN(Vcall_001721dc_2, GT_LOAD_P(Vtable_001721dc_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_40, object_ptr, 1);
  if (GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj2, frame.slot_40) == 0)
  {
    FUN_00257b7c(gen_str_0049edd8);
  }
  call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001721dc_1_f, GT_LOAD_P(Vtable_001721dc_obj2, GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj2, frame.slot_40)->ptr_0)->ptr_54)(GT_LOAD_P(LocalView_b05_ui_01_001721dc_obj2, frame.slot_40)));
  object->f32_4 = GenBitsF32((u32) call_result);
  object->f32_0 = GenBitsF32((u32) result);
  FUN_002579ec(&frame.slot_40);
  FUN_002579ec(frame.slot_3c);
  return object;
}
