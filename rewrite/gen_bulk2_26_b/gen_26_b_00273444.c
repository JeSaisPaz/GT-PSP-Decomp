/* GT PSP EBOOT 0x00273444 - leaf helper */
#include "gen_bulk2_26_b.h"

GenObj_26_b_arg0_31f084 *gen_26_b_00273444(GenObj_26_b_arg0_31f084 *object, GenObj_26_b_arg1_1b955b *object2)
{
  u32 result;
  GenObj_26_b_00273444_ptr *entry;
  result = GT_LOAD_FN(GenVfn_00273444_1, GT_LOAD_P(GenVt_00273444_object2, object2->f_0)->f_24)(object2, object2);
  gen_callee_0028e3f4(object, result);
  entry = GT_LOAD_P(GenObj_26_b_00273444_ptr, object->f_0);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00273444_2, GT_LOAD_P(GenVt_00273444_ptr, entry->f_0)->f_1c)(entry, object2);
  }
  return object;
}
