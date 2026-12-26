/* GT PSP EBOOT 0x003e06a8 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e06a8(GenObj_3d_d_arg0_537b44 *value)
{
  s32 offset;
  GenObj_3d_d_003e06a8_tmp2 *entry;
  GenObj_3d_d_003e06a8_ptr *entry2;
  entry = GT_LOAD_P(GenObj_3d_d_003e06a8_tmp2, value->f_c);
  if (entry == 0)
  {
    return;
  }
  gen_callee_003e027c(((void *) entry) + 0x98);
  gen_callee_00324be0(((void *) entry) + 0x6c);
  gen_callee_003283bc(((void *) entry) + 8);
  entry2 = GT_LOAD_P(GenObj_3d_d_003e06a8_ptr, entry->f_4);
  if ((entry2 != 0) && ((offset = entry2->f_4, entry2->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003e06a8_1, GT_LOAD_P(GenVt_003e06a8_ptr, entry2->f_0)->f_8)(entry2);
    offset = entry2->f_8;
    entry2->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003e06a8_1, GT_LOAD_P(GenVt_003e06a8_ptr, entry2->f_0)->f_c)(entry2);
    }
  }
  gen_callee_00360654(entry);
  return;
}
