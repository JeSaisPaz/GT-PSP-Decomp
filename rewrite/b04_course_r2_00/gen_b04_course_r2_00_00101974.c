/* GT PSP EBOOT 0x00101974 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00101974(u32 *object)
{
  *object = gt_fpu_bits(gen_data_004e5f28);
  return;
}
