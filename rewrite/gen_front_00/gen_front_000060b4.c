/* GT PSP EBOOT 0x000060b4 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_000060b4(GenObj_front_arg0_b088e6 *object, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_front_000060b4_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b5c78);
  GT_STORE_P(object->f_38 , gen_tbl_004b5ed0);
  entry = (void *) GT_LOAD_P(void, object->f_11c_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000060b4_1, GT_LOAD_P(GenVt_000060b4_ptr, entry->f_0)->f_0)(entry, object->f_118, gt_ptr_from_u32(value3));
    object->f_11c = 0;
    object->f_118 = 0;
  }
  gen_callee_001fe98c(object);
  return gen_callee_00257c54(object, 0x120, 4);
}
