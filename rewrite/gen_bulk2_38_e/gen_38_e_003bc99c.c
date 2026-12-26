/* GT PSP EBOOT 0x003bc99c - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg2_1123db *gen_38_e_003bc99c(GenObj_38_e_arg2_1123db *object, u32 *object2, GenObj_38_e_arg2_1123db *object3)
{
  GenObj_38_e_003bc99c_tmp *entry;
  for (; ((void *) object2) != object; object = ((void *) object) + 8)
  {
    if (object3 != 0)
    {
      object3->f_0 = object->f_0;
      entry = GT_LOAD_P(GenObj_38_e_003bc99c_tmp, object->f_4);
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
