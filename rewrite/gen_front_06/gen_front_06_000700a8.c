/* GT PSP EBOOT 0x000700a8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000700a8(GenObj_front_06_arg0_d09ce9 *value)
{
  GenObj_front_06_000700a8_tmp *entry;
  GenObj_front_06_000700a8_ptr *entry2;
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_front_06_000700a8_tmp, value->f_c)) + (((u32) GT_LOAD_P(GenObj_front_06_000700a8_tmp, value->f_c)->f_25) * 8))) + 0x10;
  entry2 = (void *) GT_LOAD_P(void, entry->f_8_ptr);
  entry->f_4 = 0;
  entry->f_8 = 0;
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, value->f_14);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000700a8_1, GT_LOAD_P(GenVt_000700a8_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, value->f_14);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000700a8_1, GT_LOAD_P(GenVt_000700a8_ptr, entry2->f_0)->f_c)(entry2);
  }
  entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, value->f_14);
  label_1:
  entry = ((void *) (((void *) entry) + (((u32) entry->f_25) * 8))) + 0x10;

  entry2 = (void *) GT_LOAD_P(void, entry->f_8_ptr);
  entry->f_4 = 0;
  entry->f_8 = 0;
  if ((entry2 != 0) && ((entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, entry2->f_4), GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1)), entry == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_000700a8_1, GT_LOAD_P(GenVt_000700a8_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_front_06_000700a8_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_000700a8_1, GT_LOAD_P(GenVt_000700a8_ptr, entry2->f_0)->f_c)(entry2);
      return;
    }
  }
  return;
}
