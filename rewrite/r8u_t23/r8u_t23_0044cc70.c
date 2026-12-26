/* GT PSP EBOOT 0x0044cc70 - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044cc70(GenObj_t23_arg0_d06ffd *object, u32 value2, u32 value3)
{
  s32 offset;
  GenObj_t23_0044cc70_ptr *entry;
  entry = GT_LOAD_P(GenObj_t23_0044cc70_ptr, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004d68f8);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), (offset + (-1)) == 0)))
  {
    GT_LOAD_FN(GenVfn_0044cc70_1, GT_LOAD_P(GenVt_0044cc70_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  gen_callee_00360654(object);
  return;
}
