/* GT PSP EBOOT 0x003e03b0 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e03b0(GenObj_3d_d_arg0_7ecaa2 *object, GenObj_3d_d_arg0_7ecaa2 *object2)
{
  GenObj_3d_d_003e03b0_tmp *entry;
  object->f_0 = object2->f_0;
  entry = GT_LOAD_P(GenObj_3d_d_003e03b0_tmp, object2->f_4);
  GT_STORE_P(object->f_4 , entry);
  if (entry != 0)
  {
    GT_STORE_P(entry->f_4 , ((void *) GT_LOAD_P(void, entry->f_4)) + 1);
  }
  return;
}
