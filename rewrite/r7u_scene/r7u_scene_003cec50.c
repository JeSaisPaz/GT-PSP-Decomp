/* GT PSP EBOOT 0x003cec50 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cec50(s32 value)
{
  if (value == 0)
  {
    return;
  }
  r7u_callee_002f35a0(gt_ptr_from_u32(value));
  return;
}
