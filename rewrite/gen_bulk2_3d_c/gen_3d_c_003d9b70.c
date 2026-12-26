/* GT PSP EBOOT 0x003d9b70 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9b70(GenObj_3d_c_arg0_1cc627 *object, s32 value2, GenObj_3d_c_arg0_1cc627 *object3)
{
  s32 offset;
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        object->f_0 = object3->f_0;
        object->f_1 = object3->f_1;
      }
      object = ((void *) object) + 2;
    }
    while (value2 != offset);
  }
  return;
}
