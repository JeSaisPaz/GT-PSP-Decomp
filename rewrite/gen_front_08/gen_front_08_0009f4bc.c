/* GT PSP EBOOT 0x0009f4bc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009f4bc(GenObj_front_08_arg0_ee8434 *object)
{
  GenObj_front_08_0009f4bc_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004be800);
  GT_STORE_P(object->f_4 , gen_tbl_004be898);
  gen_callee_db9a05_0009f22c(object);
  entry = (void *) GT_LOAD_P(void, object->f_5c_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0009f4bc_1, GT_LOAD_P(GenVt_0009f4bc_ptr, entry->f_0)->f_0)(entry, object->f_58);
    object->f_5c = 0;
    object->f_58 = 0;
  }
  GT_STORE_P(object->f_4 , gen_tbl_004be8e0);
  GT_STORE_P(object->f_0 , gen_tbl_004be8f8);
  return gen_callee_b738e8_00360654(object);
}
