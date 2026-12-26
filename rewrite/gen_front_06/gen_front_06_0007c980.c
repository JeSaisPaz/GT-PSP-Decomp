/* GT PSP EBOOT 0x0007c980 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007c980(GenObj_front_06_arg0_45490c *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  GenObj_front_06_0007c980_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd2a0);
  entry = (void *) GT_LOAD_P(void, object->f_10_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007c980_1, GT_LOAD_P(GenVt_0007c980_ptr, entry->f_0)->f_0)(entry, object->f_c, gt_ptr_from_u32(value3), fvalue4);
    object->f_c = 0;
    object->f_10 = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  return;
}
