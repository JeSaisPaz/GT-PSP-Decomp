/* GT PSP EBOOT 0x00113520 - leaf helper */
#include "b04_course_r2_00.h"
void *gen_b04_course_r2_00_00113520(void *value, Arg1Object_ba81e8 *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) fvalue6;
  (void) fvalue7;
  (void) fvalue8;
  (void) value3;
  (void) value4;
  (void) value5;
  Frame_00113520 frame;
  LocalView_b04_course_r2_00_00113520_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00113520_ptr, value2->ptr_4);
  if (object_ptr == 0)
  {
    FUN_0034a648(value, &frame.slot_30);
  }
  else
  {
    GT_LOAD_FN(Vcall_00113520_2, GT_LOAD_P(Vtable_00113520_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr, &frame.slot_30, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
    GT_LOAD_FN(Vcall_00113520_1, GT_LOAD_P(Vtable_00113520_obj1, ((LocalView_b04_course_r2_00_00113520_obj1 *) GT_LOAD_P(LocalView_b04_course_r2_00_00113520_ptr, value2->ptr_4))->ptr_0)->ptr_14)(GT_LOAD_P(LocalView_b04_course_r2_00_00113520_ptr, value2->ptr_4), frame.slot_24);
    FUN_00347114(gt_fpu_from_bits(frame.slot_30), gt_fpu_from_bits(frame.slot_2c), gt_fpu_from_bits(frame.slot_28), frame.slot_24, value);
    thunk_FUN_0034cd70(value);
  }
  return value;
}
