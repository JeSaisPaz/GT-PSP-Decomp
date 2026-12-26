/* GT PSP EBOOT 0x0011c1b4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c1b4(s32 value)
{
  FUN_caf3_00122384(gt_ptr_from_u32((u32) (value + 0xc)), 0.0f);
  return;
}
