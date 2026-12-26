/* GT PSP EBOOT 0x0006d04c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006d04c(GenObj_front_06_arg0_54e901 *object, u32 value2, u32 value3, float fvalue4)
{
  GenObj_front_06_0006d04c_ptr *entry;
  GenObj_front_06_0006d04c_ptr2 *entry2;
  GT_STORE_P(object->f_0 , gen_tbl_004bb948);
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_front_06_0006d04c_ptr, object->f_c)->f_80_ptr1);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0006d04c_1, GT_LOAD_P(GenVt_0006d04c_ptr, entry->f_0)->f_2c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    GT_STORE_P(GT_LOAD_P(GenObj_front_06_0006d04c_ptr, object->f_c)->f_80 , 0);
  }
  entry2 = (void *) GT_LOAD_P(void, object->f_10_ptr);
  if (entry2 != 0)
  {
    GT_LOAD_FN(GenVfn_0006d04c_2, GT_LOAD_P(GenVt_0006d04c_ptr2, entry2->f_0)->f_0)(entry2, GT_LOAD_P(GenObj_front_06_0006d04c_ptr, object->f_c));
    GT_STORE_P(object->f_c , 0);
    object->f_10 = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  return;
}
