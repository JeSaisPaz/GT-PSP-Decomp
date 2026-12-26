/* GT PSP EBOOT 0x0041bbd4 - leaf helper */
#include "gen_bulk2_3d_v.h"

u32 *gen_3d_v_0041bbd4(u32 *object, u32 *object2, u32 *object3)
{
  for (; object != object2; object = ((void *) object) + 4)
  {
    if (object3 != 0)
    {
      *object3 = *object;
    }
    object3 = ((void *) object3) + 4;
  }

  return object3;
}
