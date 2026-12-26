/* GT PSP EBOOT 0x003f4de8 - leaf helper */
#include "gen_bulk2_3d_k.h"

u32 *gen_3d_k_003f4de8(u32 *object, u32 *object2, u32 *object3)
{
  u32 *handle;
  if (object != object2)
  {
    do
    {
      handle = ((void *) object) + 4;
      if (object3 != 0)
      {
        *object3 = *object;
      }
      object3 = ((void *) object3) + 4;
      object = handle;
    }
    while (handle != object2);
  }
  return object3;
}
