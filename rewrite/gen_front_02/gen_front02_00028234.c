/* GT PSP EBOOT 0x00028234 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_00028234(GenObj_front02_arg0_562cac *object, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_front02_00028234_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b7bc0);
  object->f_14 = 0;
  entry = (void *) GT_LOAD_P(void, object->f_1c_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00028234_1, GT_LOAD_P(GenVt_00028234_ptr, entry->f_0)->f_0)(entry, object->f_18, gt_ptr_from_u32(value3));
    object->f_1c = 0;
    object->f_18 = 0;
  }
  gen_callee_002264b0(object);
  return gen_callee_00257c54(object, 0x20, 4);
}
