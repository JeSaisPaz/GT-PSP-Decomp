/* GT PSP EBOOT 0x0007a3c8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007a3c8(GenObj_front_06_arg0_79bbe7 *object, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_front_06_0007a3c8_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd090);
  entry = (void *) GT_LOAD_P(void, object->f_74_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007a3c8_1, GT_LOAD_P(GenVt_0007a3c8_ptr, entry->f_0)->f_0)(entry, object->f_70, gt_ptr_from_u32(value3));
    object->f_74 = 0;
    object->f_70 = 0;
  }
  gen_callee_822f17_00066858(object);
  gen_callee_b738e8_00360654(object);
  return;
}
