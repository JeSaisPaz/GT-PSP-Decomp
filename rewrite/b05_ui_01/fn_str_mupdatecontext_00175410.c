/* GT PSP EBOOT 0x00175410 - leaf helper */
#include "b05_ui_01.h"
#include "../include/gt_fpu.h"
void fn_str_mupdatecontext_00175410(u8 *object, u32 value2, s32 value3, Arg3Object_20e8be *object4)
{
  Frame_00175410 frame;
  float value_f;
  u32 result;
  s32 word;
  LocalView_b05_ui_01_00175410_ptr *object_ptr;
  (void) value2;
  if (value3 == 2)
  {
    FUN_70d5_00174000(frame.slot_2c, value2);
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00175410_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00175410_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00175410_ptr, object_ptr->ptr_0);
    }
    value_f = GenBitsF32((u32) GT_LOAD_FN(Vcall_00175410_1, GT_LOAD_P(Vtable_00175410_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00175410_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    result = GT_LOAD_FN(Vcall_00175410_1, GT_LOAD_P(Vtable_00175410_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    value_f = FUN_72b8_00173290(frame.slot_2c[0], gt_fpu_bits(value_f), result);
    FUN_c667_00283eec(&frame.slot_30, value_f);
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
