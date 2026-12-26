/* GT PSP EBOOT 0x000701e4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000701e4(GenObj_front_06_arg0_45490c *object)
{
  GenObj_front_06_000701e4_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bba98);
  gen_callee_f33493_000700a8(object->f_c);
  entry = (void *) GT_LOAD_P(void, object->f_10_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000701e4_1, GT_LOAD_P(GenVt_000701e4_ptr, entry->f_0)->f_0)(entry, object->f_c);
    object->f_10 = 0;
    object->f_c = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  gen_callee_b738e8_00360654(object);
  return;
}
