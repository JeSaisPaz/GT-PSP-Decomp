/* GT PSP EBOOT 0x003a5248 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

GenObj_38_c_nt_arg2_d672b2 *gen_38_c_nt_003a5248(GenObj_38_c_nt_arg2_d672b2 *object, u32 *object2, GenObj_38_c_nt_arg2_d672b2 *object3)
{
  GenObj_38_c_nt_003a5248_tmp *entry;
  for (; ((void *) object) != object2; object = ((void *) object) + 8)
  {
    if (object3 != 0)
    {
      object3->f_0 = object->f_0;
      entry = GT_LOAD_P(GenObj_38_c_nt_003a5248_tmp, object->f_4);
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
