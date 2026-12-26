/* GT PSP EBOOT 0x002ef084 - leaf helper */
#include "gen_bulk2_2c_f.h"

void *gen_2c_f_002ef084(void *value, GenObj_2c_f_arg1_2d6997 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  GenFrame_002ef084 frame;
  GenObj_2c_f_002ef084_ptr *entry;
  s32 word;
  float fvalue;
  float fvalue2;
  entry = GT_LOAD_P(GenObj_2c_f_002ef084_ptr, value2->f_4);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_2c_f_002ef084_ptr, value2->f_8);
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
  GT_LOAD_FN(GenVfn_002ef084_1, GT_LOAD_P(GenVt_002ef084_ptr, entry->f_0)->f_8)(frame.f_60, entry, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
  fvalue2 = value2->f_10;
  if (value2->f_14 != 0.0f)
  {
    fvalue = (float) gen_callee_00362604(value2->f_14 * 0.008726646f);
    fvalue2 = (fvalue2 * fvalue) * frame.f_4c;
  }
  frame.f_3c = frame.f_3c + (value2->f_18 + value2->f_18);
  frame.f_40 = frame.f_40 + (((-value2->f_c) / fvalue2) * frame.f_60[0]);
  gen_callee2_0034a734(value, frame.f_60);
  return value;
}
