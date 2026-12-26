/* GT PSP EBOOT 0x003ae620 - leaf helper */
#include "gen_bulk2_38_d.h"

GenObj_38_d_arg0_5e7c0a *gen_38_d_003ae620(GenObj_38_d_arg0_5e7c0a *object, s32 *object2, GenObj_38_d_arg0_5e7c0a *object3)
{
  GenObj_38_d_003ae620_tmp *entry;
  while (((void *) object) != object2)
  {
    if (object3 != 0)
    {
      entry = GT_LOAD_P(GenObj_38_d_003ae620_tmp, object->f_0);
      GT_STORE_P(object3->f_0 , entry);
      if (entry != 0)
      {
        entry->f_10 = entry->f_10 + 1;
      }
    }
    object3 = ((void *) object3) + 4;
    object = ((void *) object) + 4;
  }

  return object3;
}
