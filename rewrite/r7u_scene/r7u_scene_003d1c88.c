/* GT PSP EBOOT 0x003d1c88 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003d1c88(u32 value, R7uObj_003d1c88_object2 *object2, s32 value3)
{
  s32 tmp;
  s32 tmp2;
  s32 tmp3;
  r7u_callee_003d1b24(value, object2);
  tmp = object2->f_0;
  if ((tmp != 0) && ((tmp3 = 0, value3 != 0)))
  {
    while (1)
    {
      tmp2 = tmp3 * 0x40;
      tmp3 = tmp3 + 1;
      r7u_callee_00104f00(tmp + tmp2, value);
      if (value3 == tmp3)
        break;
      tmp = object2->f_0;
    }

  }
  return;
}
