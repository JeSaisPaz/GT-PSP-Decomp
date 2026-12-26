/* GT PSP EBOOT 0x00121bac - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121bac(Arg0Object_9ccb25 *value, u32 value2)
{
  return (u8) ((value->u32_30 & value2) != 0);
}
