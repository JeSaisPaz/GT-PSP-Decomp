/* GT PSP EBOOT 0x0002816c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_0002816c(GenObj_front02_arg0_562cac *object)
{
  GenObj_front02_0002816c_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b7bc0);
  object->f_14 = 0;
  entry = (void *) GT_LOAD_P(void, object->f_1c_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0002816c_1, GT_LOAD_P(GenVt_0002816c_ptr, entry->f_0)->f_0)(entry, object->f_18);
    object->f_1c = 0;
    object->f_18 = 0;
  }
  return gen_callee_002264b0(object);
}
