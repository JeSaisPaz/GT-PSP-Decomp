/* GT PSP EBOOT 0x00014430 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00014430(GenObj_front_arg0_887f24 *object)
{
  GenObj_front_00014430_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004ba1f0);
  entry = (void *) GT_LOAD_P(void, object->f_18_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00014430_1, GT_LOAD_P(GenVt_00014430_ptr, entry->f_0)->f_0)(entry, object->f_14);
    object->f_18 = 0;
    object->f_14 = 0;
  }
  return gen_callee_002740b0(object);
}
