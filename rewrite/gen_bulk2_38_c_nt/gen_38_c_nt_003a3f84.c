/* GT PSP EBOOT 0x003a3f84 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

GenObj_38_c_nt_arg2_090b00 *gen_38_c_nt_003a3f84(GenObj_38_c_nt_arg2_090b00 *object, u32 *object2, GenObj_38_c_nt_arg2_090b00 *object3)
{
  GenObj_38_c_nt_003a3f84_tmp *entry;
  for (; ((void *) object2) != object; object = ((void *) object) + 8)
  {
    if (object3 != 0)
    {
      object3->f_0 = object->f_0;
      entry = GT_LOAD_P(GenObj_38_c_nt_003a3f84_tmp, object->f_4);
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
