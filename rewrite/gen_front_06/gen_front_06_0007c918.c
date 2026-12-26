/* GT PSP EBOOT 0x0007c918 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007c918(GenObj_front_06_arg0_45490c *object)
{
  GenObj_front_06_0007c918_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd2a0);
  entry = (void *) GT_LOAD_P(void, object->f_10_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007c918_1, GT_LOAD_P(GenVt_0007c918_ptr, entry->f_0)->f_0)(entry, object->f_c);
    object->f_c = 0;
    object->f_10 = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  return;
}
