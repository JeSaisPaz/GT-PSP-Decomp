/* GT PSP EBOOT 0x00105af0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105af0(u32 value, Arg1Object_c76783 *object2)
{
  (void) value;
  FUN_00105a5c(object2->f32_0, object2->f32_4, object2->f32_8, gt_ptr_from_u32(value));
  return;
}
