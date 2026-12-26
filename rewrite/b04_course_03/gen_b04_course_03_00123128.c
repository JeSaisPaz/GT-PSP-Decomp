/* GT PSP EBOOT 0x00123128 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00123128(void)
{
  u32 value;
  value = gen_data_004ee8bc;
  gen_data_004ee8bc = value + 1;
  return value;
}
