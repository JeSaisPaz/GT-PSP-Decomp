/* GT PSP EBOOT 0x00121bec - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00121bec(Arg0Object_9d3597 *value, u32 value2)
{
  return (u8) ((value->u32_10 & value2) != 0);
}
