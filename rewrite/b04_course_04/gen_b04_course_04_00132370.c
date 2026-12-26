/* GT PSP EBOOT 0x00132370 - leaf helper */
#include "b04_course_04.h"
void *gen_b04_course_04_00132370(u32 *object)
{
  Frame_00132370 frame;
  u32 result;
  LocalView_b04_course_04_00132370_tmp2 *object_ptr;
  result = FUN_001323fc();
  FUN_00132584(result, ((u64) object[13] << 32) | object[12], &frame);
  object_ptr = FUN_e85b_001323fc();
  return gt_ptr_from_u32(FUN_02d4_00133d90(object_ptr->u32_1ec, frame.slot_84));
}
