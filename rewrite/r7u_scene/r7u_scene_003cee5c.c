/* GT PSP EBOOT 0x003cee5c - leaf helper */
#include "r7u_scene.h"

u32 r7u_scene_003cee5c(u32 value, u32 value2, s8 value3)
{
  u32 tmp;
  tmp = r7u_callee_002ee724(value2);
  if (value3 != '\0')
  {
    r7u_callee_003565e0(7, value, tmp, 1, 0);
    tmp = value;
  }
  return tmp;
}
