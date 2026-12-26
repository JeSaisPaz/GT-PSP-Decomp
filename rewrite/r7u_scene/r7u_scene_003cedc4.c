/* GT PSP EBOOT 0x003cedc4 - leaf helper */
#include "r7u_scene.h"

s32 r7u_scene_003cedc4(u32 value, s32 value2)
{
  s32 tmp;
  (void) value;
  if (value2 < 0)
  {
    tmp = r7u_callee_002ee954(gt_ptr_from_u32(value));
    return tmp;
  }
  return value2;
}
