/* GT PSP EBOOT 0x003ceddc - leaf helper */
#include "r7u_scene.h"

s32 r7u_scene_003ceddc(R7uObj_003ceddc_object *object, s32 value2)
{
  s32 tmp;
  if (value2 < 0)
  {
    tmp = r7u_callee2_002ee954(GT_LOAD_P(void, object->f_0));
    return tmp;
  }
  return value2;
}
