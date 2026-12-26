/* GT PSP EBOOT 0x0007b704 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007b704(GenObj_front_06_arg0_878721 *object)
{
  GenObj_front_06_0007b704_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd1c8);
  GT_STORE_P(object->f_70 , gen_tbl_004bd204);
  gen_callee_d97943_00066a0c(object, 5);
  gen_callee_d97943_00066a0c(object, 2);
  gen_callee_d97943_00066a0c(object, 4);
  gen_callee_d97943_00066a0c(object, 6);
  gen_callee_d97943_00066a0c(object, 3);
  entry = (void *) GT_LOAD_P(void, object->f_78_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007b704_1, GT_LOAD_P(GenVt_0007b704_ptr, entry->f_0)->f_0)(entry, object->f_74);
    object->f_78 = 0;
    object->f_74 = 0;
  }
  GT_STORE_P(object->f_70 , gen_tbl_004bd180);
  gen_callee_822f17_00066858(object);
  return gen_callee_b738e8_00360654(object);
}
