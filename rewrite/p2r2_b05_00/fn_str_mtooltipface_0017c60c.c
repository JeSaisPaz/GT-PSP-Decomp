/* GT PSP EBOOT 0x0017c60c - leaf helper */
#include "p2r2_b05_00.h"
#include "../include/gt_fpu.h"
void fn_str_mtooltipface_0017c60c(u32 *object, u32 value2, s32 value3, Arg3Object_4be2c3 *object4)
{
  Frame_0017c60c frame;
  LocalView_p2r2_b05_00_0017c60c_ptr *object_ptr;
  FnPtr_0017c60c_ptr2 value;
  float result;
  Vtable_0017c60c_tmp *item_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_1c)))[0]);
    result = GT_LOAD_FN(Vcall_0017c60c_1, item_ptr->ptr_1ac)(GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_1c));
    FUN_00283eec(frame.slot_18, result);
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_20)))[0]);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_ptr, object4->ptr_0);
    value = GT_LOAD_FN(FnPtr_0017c60c_ptr2, item_ptr->ptr_1b4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
    }
    result = GenBitsF32(gt_fpu_bits(GT_LOAD_FN(Vcall_0017c60c_1, GT_LOAD_P(Vtable_0017c60c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr)));
    (*value)(gt_fpu_bits(result), GT_LOAD_P(LocalView_p2r2_b05_00_0017c60c_obj1, frame.slot_20));
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
