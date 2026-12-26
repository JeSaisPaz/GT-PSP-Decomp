/* GT PSP EBOOT 0x0015ea20 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015ea20(GenObj_r3_rows_arg0_29d0a8 *value)
{
  s32 offset;
  GenObj_r3_rows_0015ea20_ptr *entry;
  gen_callee_003306b4(((void *) value) + 0x40);
  gen_callee_003e0084(((void *) value) + 8);
  entry = GT_LOAD_P(GenObj_r3_rows_0015ea20_ptr, value->f_4);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0015ea20_1, GT_LOAD_P(GenVt_0015ea20_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0015ea20_1, GT_LOAD_P(GenVt_0015ea20_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
