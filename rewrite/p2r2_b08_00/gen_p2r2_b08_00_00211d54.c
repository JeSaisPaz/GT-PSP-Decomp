/* GT PSP EBOOT 0x00211d54 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00211d54(s32 *object, void *object2, void *object3)
{
  u32 result;
  s32 state;
  state = *object;
  if (state == 0)
  {
    result = FUN_00211800(object, object2, object3, 0);
  }
  else
  {
    result = 0;
    if (((-1) < state) && (state < 3))
    {
      result = FUN_00211ba8(gt_u32_from_ptr(object), object2, object3);
    }
  }
  return result;
}
