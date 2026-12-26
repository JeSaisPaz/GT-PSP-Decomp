/* GT PSP EBOOT 0x003a1264 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a1264(u32 *object, u32 *object2, u32 *object3)
{
  for (; object != object2; object = ((void *) object) + 4)
  {
    if (object3 != 0)
    {
      *object3 = *object;
    }
    object3 = ((void *) object3) + 4;
  }

  return;
}
