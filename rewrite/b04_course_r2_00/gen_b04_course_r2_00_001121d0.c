/* GT PSP EBOOT 0x001121d0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001121d0(u32 value1, u32 value2)
{
  (void) value1;
  fn_str_drift_start_02ab_00112138(gen_arrs32_004ee05c, value2);
  return;
}
