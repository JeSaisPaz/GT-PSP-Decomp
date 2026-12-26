/* GT PSP EBOOT 0x0007e928 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007e928(GenObj_front_06_arg0_754dee *object)
{
  GenObj_front_06_0007e928_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd460);
  gen_callee_e82538_0007e854(object->f_c, object->f_8);
  entry = (void *) GT_LOAD_P(void, object->f_10_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007e928_1, GT_LOAD_P(GenVt_0007e928_ptr, entry->f_0)->f_0)(entry, object->f_c);
    object->f_10 = 0;
    object->f_c = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  gen_callee_b738e8_00360654(object);
  return;
}
