/* GT PSP EBOOT 0x00121bfc - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121bfc(Arg0Object_87dd4f *value, u32 value2)
{
  return (u8) ((value->u32_24 & value2) != 0);
}
