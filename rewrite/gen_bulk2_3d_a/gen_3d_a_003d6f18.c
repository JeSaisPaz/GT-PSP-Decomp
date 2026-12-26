/* GT PSP EBOOT 0x003d6f18 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d6f18(u32 value, GenObj_3d_a_arg1_63b0e9 *object2, u32 value3, float fvalue4)
{
  GenObj_3d_a_003d6f18_ptr *entry;
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  entry = (void *) GT_LOAD_P(void, object2->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_003d6f18_1, GT_LOAD_P(GenVt_003d6f18_ptr, entry->f_0)->f_0)(entry, object2->f_0, gt_ptr_from_u32(value3), fvalue4);
    object2->f_4 = 0;
    object2->f_0 = 0;
  }
  gen_callee_00360654(object2);
  return;
}
