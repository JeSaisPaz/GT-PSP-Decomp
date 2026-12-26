/* GT PSP EBOOT 0x0006a980 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006a980(GenObj_front_06_arg0_79bbe7 *object)
{
  GenObj_front_06_0006a980_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bb7d8);
  gen_callee_d97943_00066a0c(object, 5);
  gen_callee_d97943_00066a0c(object, 2);
  entry = (void *) GT_LOAD_P(void, object->f_74_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0006a980_1, GT_LOAD_P(GenVt_0006a980_ptr, entry->f_0)->f_0)(entry, object->f_70);
    object->f_74 = 0;
    object->f_70 = 0;
  }
  gen_callee_822f17_00066858(object);
  gen_callee_b738e8_00360654(object);
  return;
}
