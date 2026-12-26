/* GT PSP EBOOT 0x00121c0c - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121c0c(Arg0Object_cf4ad9 *value, u32 value2)
{
  return (u8) ((value->u32_18 & value2) != 0);
}
