/* GT PSP EBOOT 0x003adcdc - leaf helper */
#include "gen_bulk2_38_d.h"

u32 *gen_38_d_003adcdc(u32 *object, u32 *object2, u32 *object3)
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
    while (object2 != handle);
  }
  return object3;
}
