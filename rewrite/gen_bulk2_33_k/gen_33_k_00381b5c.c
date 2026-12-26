/* GT PSP EBOOT 0x00381b5c - leaf helper */
#include "gen_bulk2_33_k.h"

void gen_33_k_00381b5c(u32 *object, u32 *object2, u32 *object3)
{
  if (object != object2)
  {
    do
    {
      if (object3 != object)
      {
        gen_callee_00257ad8(object, *object3);
      }
      object = ((void *) object) + 4;
    }
    while (object != object2);
  }
  return;
}
