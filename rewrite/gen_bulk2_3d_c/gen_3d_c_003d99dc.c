/* GT PSP EBOOT 0x003d99dc - leaf helper */
#include "gen_bulk2_3d_c.h"

GenObj_3d_c_arg2_1cc627 *gen_3d_c_003d99dc(GenObj_3d_c_arg2_1cc627 *object, u8 *object2, GenObj_3d_c_arg2_1cc627 *object3)
{
  for (; ((void *) object) != object2; object = ((void *) object) + 2)
  {
    if (object3 != 0)
    {
      object3->f_0 = object->f_0;
      object3->f_1 = object->f_1;
    }
    object3 = ((void *) object3) + 2;
  }

  return object3;
}
