/* GT PSP EBOOT 0x003d8080 - leaf helper */
#include "gen_bulk2_3d_a.h"

GenObj_3d_a_arg2_c755ec *gen_3d_a_003d8080(GenObj_3d_a_arg2_c755ec *object, u32 *object2, GenObj_3d_a_arg2_c755ec *object3)
{
  GenObj_3d_a_003d8080_tmp *entry;
  for (; ((void *) object) != object2; object = ((void *) object) + 8)
  {
    if (object3 != 0)
    {
      object3->f_0 = object->f_0;
      entry = GT_LOAD_P(GenObj_3d_a_003d8080_tmp, object->f_4);
      GT_STORE_P(object3->f_4 , entry);
      if (entry != 0)
      {
        entry->f_4 = entry->f_4 + 1;
      }
    }
    object3 = ((void *) object3) + 8;
  }

  return object3;
}
