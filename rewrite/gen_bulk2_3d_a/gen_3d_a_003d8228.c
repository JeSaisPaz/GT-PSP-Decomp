/* GT PSP EBOOT 0x003d8228 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d8228(GenObj_3d_a_arg0_a38aff *object, u32 *object2, GenObj_3d_a_arg2_fc6ec9 *object3)
{
  s32 offset;
  GenObj_3d_a_003d8228_ptr *entry;
  GenObj_3d_a_003d8228_tmp2 *entry2;
  GenObj_3d_a_003d8228_ptr2 *entry3;
  if (((void *) object) != object2)
  {
    do
    {
      object->f_0 = object3->f_0;
      entry2 = GT_LOAD_P(GenObj_3d_a_003d8228_tmp2, object3->f_4);
      entry3 = (void *) (&object->f_4);
      if (((void *) entry2) != GT_LOAD_P(GenObj_3d_a_003d8228_ptr2, object->f_4))
      {
        if (entry2 == 0)
        {
          entry = (void *) GT_LOAD_P(GenObj_3d_a_003d8228_tmp2, entry3->f_0);
        }
        else
        {
          entry2->f_4 = entry2->f_4 + 1;
          entry = (void *) GT_LOAD_P(GenObj_3d_a_003d8228_tmp2, entry3->f_0);
        }
        if (entry == 0)
        {
          label_1:
          GT_STORE_P(entry3->f_0 , entry2);

        }
        else
        {
          offset = entry->f_4;
          entry->f_4 = offset + (-1);
          if (offset == 1)
          {
            GT_LOAD_FN(GenVfn_003d8228_1, GT_LOAD_P(GenVt_003d8228_ptr, entry->f_0)->f_8)(entry);
            offset = entry->f_8;
            entry->f_8 = offset + (-1);
            if (offset == 1)
            {
              GT_LOAD_FN(GenVfn_003d8228_1, GT_LOAD_P(GenVt_003d8228_ptr, entry->f_0)->f_c)(entry);
              goto label_1;
            }
            GT_STORE_P(entry3->f_0 , entry2);
          }
          else
          {
            GT_STORE_P(entry3->f_0 , entry2);
          }
        }
      }
      object = ((void *) object) + 8;
    }
    while (((void *) object) != object2);
  }
  return;
}
