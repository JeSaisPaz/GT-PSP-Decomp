/* GT PSP EBOOT 0x00132154 - leaf helper */
#include "b04_course_04.h"
void *gen_b04_course_04_00132154(u32 value, u32 value2)
{
  Frame_00132154 frame;
  LocalView_b04_course_04_00132154_tmp *object_ptr;
  FUN_00131d44(value, value2, frame.slot_30);
  object_ptr = FUN_e85b_001323fc();
  return gt_ptr_from_u32(FUN_02d4_00133d90(object_ptr->u32_1ec, frame.slot_30[0]));
}
