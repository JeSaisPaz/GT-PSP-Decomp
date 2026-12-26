/* GT PSP EBOOT 0x002ef000 - leaf helper */
#include "gen_bulk2_2c_f.h"

void *gen_2c_f_002ef000(void *value, GenObj_2c_f_arg1_07aa9a *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  GenFrame_002ef000 frame;
  GenObj_2c_f_002ef000_ptr *entry;
  s32 word;
  entry = GT_LOAD_P(GenObj_2c_f_002ef000_ptr, value2->f_4);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_2c_f_002ef000_ptr, value2->f_8);
    if (entry == 0)
    {
      gen_callee_002f0088(value, value2, value3, value4, value5, fvalue6, fvalue7, fvalue8);
      return value;
    }
    (void) word;
  }
  else
  {
    (void) word;
  }
  GT_LOAD_FN(GenVfn_002ef000_1, GT_LOAD_P(GenVt_002ef000_ptr, entry->f_0)->f_c)(frame.f_50, entry, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  frame.f_20 = frame.f_20 - value2->f_c;
  gen_callee2_0034a734(value, frame.f_50);
  return value;
}
