/* GT PSP EBOOT 0x000793bc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000793bc(GenObj_front_06_arg0_eafb33 *value)
{
  GenObj_front_06_000793bc_tmp *entry;
  GenObj_front_06_000793bc_ptr *entry2;
  entry2 = (void *) GT_LOAD_P(void, value->f_54_ptr);
  value->f_50 = 0;
  value->f_54 = 0;
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, value->f_58);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000793bc_1, GT_LOAD_P(GenVt_000793bc_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, value->f_58);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000793bc_1, GT_LOAD_P(GenVt_000793bc_ptr, entry2->f_0)->f_c)(entry2);
  }
  entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, value->f_58);
  label_1:
  entry = ((void *) (((void *) entry) + (((u32) entry->f_25) * 8))) + 0x10;

  entry2 = (void *) GT_LOAD_P(void, entry->f_8_ptr);
  entry->f_4 = 0;
  entry->f_8 = 0;
  if ((entry2 != 0) && ((entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, entry2->f_4), GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1)), entry == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_000793bc_1, GT_LOAD_P(GenVt_000793bc_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_front_06_000793bc_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_000793bc_1, GT_LOAD_P(GenVt_000793bc_ptr, entry2->f_0)->f_c)(entry2);
      return;
    }
  }
  return;
}
