/* GT PSP EBOOT 0x00067b40 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00067b40(GenObj_front_06_arg0_80a8ce *value, GenObj_front_06_arg1_eb2a9d *object2)
{
  GenObj_front_06_00067b40_tmp *entry;
  GenObj_front_06_00067b40_ptr *entry2;
  GenObj_front_06_00067b40_tmp2 *entry3;
  GenObj_front_06_00067b40_ptr2 *entry4;
  entry = GT_LOAD_P(GenObj_front_06_00067b40_tmp, value->f_4);
  entry->f_f0 = object2->f_0;
  entry3 = GT_LOAD_P(GenObj_front_06_00067b40_tmp2, object2->f_4);
  entry4 = (void *) (&entry->f_f4);
  if (((void *) entry3) == GT_LOAD_P(GenObj_front_06_00067b40_ptr2, entry->f_f4))
  {
    return;
  }
  if (entry3 == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_front_06_00067b40_tmp2, entry4->f_0);
  }
  else
  {
    entry3->f_4 = entry3->f_4 + 1;
    entry2 = (void *) GT_LOAD_P(GenObj_front_06_00067b40_tmp2, entry4->f_0);
  }
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_front_06_00067b40_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_00067b40_1, GT_LOAD_P(GenVt_00067b40_ptr, entry2->f_0)->f_8)(entry2, object2);
    entry = GT_LOAD_P(GenObj_front_06_00067b40_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_00067b40_1, GT_LOAD_P(GenVt_00067b40_ptr, entry2->f_0)->f_c)(entry2, 0);
  }
  GT_STORE_P(entry4->f_0_ptr1 , entry3);
  return;
}
