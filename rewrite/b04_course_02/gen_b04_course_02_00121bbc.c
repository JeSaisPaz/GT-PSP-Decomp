/* GT PSP EBOOT 0x00121bbc - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121bbc(Arg0Object_ea3ca1 *value, u32 value2)
{
  return (u8) ((value->u32_38 & value2) != 0);
}
