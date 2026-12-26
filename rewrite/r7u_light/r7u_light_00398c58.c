/* GT PSP EBOOT 0x00398c58 - leaf helper */
#include "r7u_light.h"

R7uObj_00398c58_object *r7u_light_00398c58(R7uObj_00398c58_object *object, u32 value2)
{
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00397d70(object, value2, 0);
  return object;
}
