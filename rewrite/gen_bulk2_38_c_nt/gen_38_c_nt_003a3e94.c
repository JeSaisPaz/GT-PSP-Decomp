/* GT PSP EBOOT 0x003a3e94 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a3e94(GenObj_38_c_nt_arg0_8665c1 *object, s32 value2, GenObj_38_c_nt_arg0_8665c1 *object3)
{
  GenObj_38_c_nt_003a3e94_tmp *entry;
  s32 offset;
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      if (object != 0)
      {
        object->f_0 = object3->f_0;
        entry = GT_LOAD_P(GenObj_38_c_nt_003a3e94_tmp, object3->f_4);
        GT_STORE_P(object->f_4 , entry);
        if (entry != 0)
        {
          entry->f_4 = entry->f_4 + 1;
        }
      }
      offset = offset + 1;
      object = ((void *) object) + 8;
    }
    while (value2 != offset);
  }
  return;
}
