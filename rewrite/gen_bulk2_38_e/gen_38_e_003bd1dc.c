/* GT PSP EBOOT 0x003bd1dc - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bd1dc(u32 value, GenObj_38_e_arg1_643082 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, u32 value7)
{
  s32 offset;
  GenObj_38_e_003bd1dc_ptr *entry;
  (void) value;
  offset = object2->f_4;
  object2->f_4 = offset + (-1);
  if ((offset + (-1)) != (-1))
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_38_e_003bd1dc_ptr, object2->f_0);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_003bd1dc_1, GT_LOAD_P(GenVt_003bd1dc_ptr, entry->f_0)->f_4)(entry, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, value7);
  }
  gen_callee_00360654(object2);
  return;
}
