/* GT PSP EBOOT 0x00066348 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00066348(GenObj_front_06_arg0_170342 *object)
{
  GenObj_front_06_00066348_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bb680);
  entry = (void *) GT_LOAD_P(void, object->f_8_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00066348_1, GT_LOAD_P(GenVt_00066348_ptr, entry->f_0)->f_0)(entry, object->f_4);
    object->f_8 = 0;
    object->f_4 = 0;
  }
  return;
}
