/* GT PSP EBOOT 0x0012f88c - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0012f88c(void)
{
  u32 result;
  result = gen_data_004ee968;
  gen_data_004ee968 = 0;
  FUN_a7cb_00360654(result);
  return;
}
