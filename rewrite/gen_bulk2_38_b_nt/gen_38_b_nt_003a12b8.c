/* GT PSP EBOOT 0x003a12b8 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a12b8(u32 *object, u32 *object2, u32 *object3)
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
  return;
}
