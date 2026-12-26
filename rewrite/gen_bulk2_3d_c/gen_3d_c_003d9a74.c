/* GT PSP EBOOT 0x003d9a74 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9a74(GenObj_3d_c_arg0_1cc627 *object, u8 *object2, GenObj_3d_c_arg0_1cc627 *object3)
{
  for (; ((void *) object2) != object; object = ((void *) object) + 2)
  {
    object->f_0 = object3->f_0;
    object->f_1 = object3->f_1;
  }

  return;
}
