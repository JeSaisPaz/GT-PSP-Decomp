/* GT PSP EBOOT 0x002ef170 - leaf helper */
#include "gen_bulk2_2c_f.h"

void *gen_2c_f_002ef170(void *value, GenObj_2c_f_arg1_dcfd96 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  GenFrame_002ef170 frame;
  GenObj_2c_f_002ef170_ptr *entry;
  s32 word;
  float fvalue;
  float fvalue2;
  entry = GT_LOAD_P(GenObj_2c_f_002ef170_ptr, value2->f_4);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_2c_f_002ef170_ptr, value2->f_8);
    if (entry == 0)
    {
      gen_callee_002f0294(value, value2);
      return value;
    }
    (void) word;
  }
  else
  {
    (void) word;
  }
  GT_LOAD_FN(GenVfn_002ef170_1, GT_LOAD_P(GenVt_002ef170_ptr, entry->f_0)->f_8)(frame.f_50, entry, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
  fvalue2 = value2->f_c + (value2->f_14 * frame.f_50[0]);
  fvalue = value2->f_10 + (value2->f_18 * frame.f_3c);
  frame.f_30 = frame.f_30 + (fvalue2 + fvalue2);
  frame.f_2c = frame.f_2c + (fvalue + fvalue);
  gen_callee2_0034a734(value, frame.f_50);
  return value;
}
