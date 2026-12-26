/* GT PSP EBOOT 0x0031617c - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_0031617c(GenObj_2c_l_arg0_37361f *value)
{
  GenObj_2c_l_0031617c_tmp *entry;
  s32 offset;
  GenObj_2c_l_0031617c_ptr *entry2;
  while ((((u8) value->f_60) != '\0') && ((entry = gen_callee_0031b3a8(((void *) value) + 0x3c), (entry == 0) || ((gen_callee2_00324c44(value), ((u8) value->f_60) != '\0')))))
  {
    entry = gen_callee_0031b2b8(((void *) value) + 0x2c);
    if (entry != 0)
    {
      gen_callee_00315ff4(entry);
      entry2 = GT_LOAD_P(GenObj_2c_l_0031617c_ptr, entry->f_14);
      if ((entry2 != 0) && ((offset = entry2->f_4, entry2->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_0031617c_1, GT_LOAD_P(GenVt_0031617c_ptr, entry2->f_0)->f_8)(entry2);
        offset = entry2->f_8;
        entry2->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0031617c_1, GT_LOAD_P(GenVt_0031617c_ptr, entry2->f_0)->f_c)(entry2);
        }
      }
      gen_callee_00330da0(((void *) entry) + 8);
      gen_callee_00360654(entry);
    }
  }

  return;
}
