/* GT PSP EBOOT 0x003cee04 - leaf helper */
#include "r7u_scene.h"

u32 r7u_scene_003cee04(u32 value, R7uObj_003cee04_object2 *object2, s8 value3)
{
  u32 tmp;
  tmp = r7u_callee_002ee724(object2->f_0);
  if (value3 != '\0')
  {
    r7u_callee_003565e0(7, value, tmp, 1, 0);
    tmp = value;
  }
  return tmp;
}
