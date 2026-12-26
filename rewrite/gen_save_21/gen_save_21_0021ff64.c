/* GT PSP EBOOT 0x0021ff64 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021ff64(GenObj_save_21_arg0_887f24 *object)
{
  GenObj_save_21_0021ff64_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004cc6f8);
  gen_callee_65d4a3_0021fa2c(object);
  entry = (void *) GT_LOAD_P(void, object->f_18_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0021ff64_1, GT_LOAD_P(GenVt_0021ff64_ptr, entry->f_0)->f_0)(entry, object->f_14);
    object->f_18 = 0;
    object->f_14 = 0;
  }
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x1c, 4);
}
