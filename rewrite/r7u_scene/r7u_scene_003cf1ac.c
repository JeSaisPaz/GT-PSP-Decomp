/* GT PSP EBOOT 0x003cf1ac - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cf1ac(R7uObj_003cf1ac_value *value, R7uObj_003cf1ac_value2 *value2)
{
  u32 tmp;
  tmp = 0;
  if (value2 != 0)
  {
    tmp = value2->f_68;
  }
  value->f_4 = tmp;
  return;
}
