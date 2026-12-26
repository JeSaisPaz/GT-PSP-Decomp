/* GT PSP EBOOT 0x00007d5c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00007d5c(GenObj_front_arg0_42b3ff *object)
{
  GenObj_front_00007d5c_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b6148);
  GT_STORE_P(object->f_38 , gen_tbl_004b6380);
  entry = (void *) GT_LOAD_P(void, object->f_ec_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00007d5c_1, GT_LOAD_P(GenVt_00007d5c_ptr, entry->f_0)->f_0)(entry, object->f_e8);
    object->f_ec = 0;
    object->f_e8 = 0;
  }
  return gen_callee2_00167c0c(object);
}
