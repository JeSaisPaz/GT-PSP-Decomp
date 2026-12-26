/* GT PSP EBOOT 0x003f4e18 - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f4e18(u32 *object, u32 *object2, u32 *object3)
{
  u32 word;
  word = *object3;
  for (; object2 != object; object = ((void *) object) + 4)
  {
    *object = word;
  }

  return;
}
