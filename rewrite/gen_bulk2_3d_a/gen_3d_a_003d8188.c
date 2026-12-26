/* GT PSP EBOOT 0x003d8188 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d8188(GenObj_3d_a_arg0_d00bbe *object, s32 value2, GenObj_3d_a_arg0_d00bbe *object3)
{
  GenObj_3d_a_003d8188_tmp *entry;
  s32 offset;
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      if (object != 0)
      {
        object->f_0 = object3->f_0;
        entry = GT_LOAD_P(GenObj_3d_a_003d8188_tmp, object3->f_4);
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
