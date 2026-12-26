/* GT PSP EBOOT 0x003163f4 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_003163f4(s32 value)
{
  GenObj_2c_l_003163f4_tmp *entry;
  s32 offset;
  GenObj_2c_l_003163f4_ptr *entry2;
  gen_callee_00315f60(gt_ptr_from_u32(value));
  while (entry = gen_callee2_0031b2b8(value + 0x2c), entry != 0)
  {
    gen_callee_00316174(entry);
    entry2 = GT_LOAD_P(GenObj_2c_l_003163f4_ptr, entry->f_14);
    if ((entry2 != 0) && ((offset = entry2->f_4, entry2->f_4 = offset + (-1), offset == 1)))
    {
      GT_LOAD_FN(GenVfn_003163f4_1, GT_LOAD_P(GenVt_003163f4_ptr, entry2->f_0)->f_8)(entry2);
      offset = entry2->f_8;
      entry2->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003163f4_1, GT_LOAD_P(GenVt_003163f4_ptr, entry2->f_0)->f_c)(entry2);
      }
    }
    gen_callee_00330da0(((void *) entry) + 8);
    gen_callee_00360654(entry);
  }

  gen_callee2_00330da0(value + 0x54);
  gen_callee2_00330da0(value + 0x44);
  gen_callee2_00330da0(value + 0x34);
  gen_callee2_00324be0(value);
}
