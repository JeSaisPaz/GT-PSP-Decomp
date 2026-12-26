/* GT PSP EBOOT 0x00112188 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00112188(u32 value, u32 value2)
{
  (void) value;
  gen_data_004ee060 = value2;
  return;
}
