/* GT PSP EBOOT 0x003eb068 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003eb068(u32 *object, u32 *object2, u32 *object3)
{
  u32 word;
  word = *object3;
  for (; object2 != object; object = ((void *) object) + 4)
  {
    *object = word;
  }

  return;
}
