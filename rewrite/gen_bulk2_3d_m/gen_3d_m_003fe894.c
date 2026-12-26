/* GT PSP EBOOT 0x003fe894 - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fe894(u32 *object, u32 *object2, u32 *object3)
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
