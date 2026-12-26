/* GT PSP EBOOT 0x0000b5c8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_0000b5c8(GenObj_front_arg0_42b3ff *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  GenObj_front_0000b5c8_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b57a8);
  GT_STORE_P(object->f_38 , gen_tbl_004b59e0);
  entry = (void *) GT_LOAD_P(void, object->f_ec_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0000b5c8_1, GT_LOAD_P(GenVt_0000b5c8_ptr, entry->f_0)->f_0)(entry, object->f_e8, gt_ptr_from_u32(value3), fvalue4);
    object->f_ec = 0;
    object->f_e8 = 0;
  }
  return gen_callee2_00167c0c(object);
}
