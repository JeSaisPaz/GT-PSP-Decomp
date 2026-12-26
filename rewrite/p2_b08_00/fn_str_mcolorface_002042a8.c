/* GT PSP EBOOT 0x002042a8 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcolorface_002042a8(u32 value, u32 value2, s32 value3, Arg3Object_e03837 *object4)
{
  Frame_002042a8 frame;
  s32 word;
  LocalView_p2_b08_00_002042a8_ptr *object_ptr;
  FnPtr_002042a8_ptr2 data_word;
  u32 result;
  u32 call_result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_00204228(gt_u32_from_ptr(frame.slot_30), value2);
    result = 0xffffffff;
    if (1 < value3)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002042a8_ptr, object4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a50b8);
        word = 0;
      }
      else
      {
        word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_002042a8_ptr, object_ptr->ptr_0);
      }
      result = GT_LOAD_FN(Vcall_002042a8_1, GT_LOAD_P(Vtable_002042a8_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    }
    if (GT_LOAD_P(LocalView_p2_b08_00_002042a8_obj1, frame.slot_30[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002042a8_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002042a8_ptr, object4->ptr_0);
    }
    data_word = GT_LOAD_FN(FnPtr_002042a8_ptr2, GT_LOAD_P(Vtable_002042a8_obj1, GT_LOAD_P(LocalView_p2_b08_00_002042a8_obj1, frame.slot_30[0])->ptr_0)->ptr_1b8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a50b8);
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_002042a8_1_f, GT_LOAD_P(Vtable_002042a8_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    (*data_word)(call_result, GT_LOAD_P(LocalView_p2_b08_00_002042a8_obj1, frame.slot_30[0]), result);
    FUN_002579ec(frame.slot_30);
  }
  return;
}
