/* GT PSP EBOOT 0x00426a50 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 *gen_t30_00426a50(u32 *object, u32 *object2, u32 *object3)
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
