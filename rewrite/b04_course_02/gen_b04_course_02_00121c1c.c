/* GT PSP EBOOT 0x00121c1c - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121c1c(Arg0Object_2ed06d *value, u32 value2)
{
  return (u8) ((value->u32_2c & value2) != 0);
}
