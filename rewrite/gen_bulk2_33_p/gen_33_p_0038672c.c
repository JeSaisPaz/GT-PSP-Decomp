/* GT PSP EBOOT 0x0038672c - leaf helper */
#include "gen_bulk2_33_p.h"

u32 gen_33_p_0038672c(u16 *object, u16 *object2, u16 *object3, u16 *object4)
{
  if (object2 == object)
  {
    label_1:
    if (object4 != object3)
    {
      return 1;
    }

  }
  else
    if (object4 != object3)
  {
    if ((*object) < (*object3))
    {
      return 1;
    }
    if ((*object) <= (*object3))
    {
      do
      {
        object = ((void *) object) + 2;
        object3 = ((void *) object3) + 2;
        if (object2 == object)
          goto label_1;
        if (object4 == object3)
        {
          return 0;
        }
        if ((*object) < (*object3))
        {
          return 1;
        }
      }
      while ((*object) <= (*object3));
    }
  }
  return 0;
}
