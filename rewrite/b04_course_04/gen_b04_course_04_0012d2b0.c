/* GT PSP EBOOT 0x0012d2b0 - leaf helper */
#include "b04_course_04.h"
void *gen_b04_course_04_0012d2b0(u32 value)
{
  LocalView_b04_course_04_0012d2b0_tmp *object_ptr;
  object_ptr = FUN_e85b_001323fc();
  return gt_ptr_from_u32(FUN_02d4_00133d90(object_ptr->u32_1ec, value));
}
