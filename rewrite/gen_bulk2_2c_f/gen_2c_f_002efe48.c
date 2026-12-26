/* GT PSP EBOOT 0x002efe48 - leaf helper */
#include "gen_bulk2_2c_f.h"

void *gen_2c_f_002efe48(void *value, GenObj_2c_f_arg1_ea20d9 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  (void) value3;
  GenFrame_002efe48 frame;
  GenObj_2c_f_002efe48_ptr *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_2c_f_002efe48_ptr, value2->f_4);
  if (entry == 0)
  {
    if (value2->f_8 == 0)
    {
      gen_callee_002f0294(value, value2);
      return value;
    }
    fvalue = value2->f_c;
  }
  else
  {
    fvalue = value2->f_c;
  }
  if ((fvalue == 0.0f) && (value2->f_10 == 1.0f))
  {
    if (entry == 0)
    {
      entry = (void *) GT_LOAD_P(void, value2->f_8_ptr);
    }
    GT_LOAD_FN(GenVfn_002efe48_1, GT_LOAD_P(GenVt_002efe48_ptr, entry->f_0)->f_8)(value, entry, 0, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
  }
  else
  {
    if (entry == 0)
    {
      entry = (void *) GT_LOAD_P(void, value2->f_8_ptr);
    }
    GT_LOAD_FN(GenVfn_002efe48_1, GT_LOAD_P(GenVt_002efe48_ptr, entry->f_0)->f_8)(frame.f_90, entry, 0, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
    frame.f_50[0] = 1.0f;
    frame.f_50[5] = value2->f_10;
    if (value2->f_c != 0.0f)
    {
      frame.f_50[0] = (frame.f_7c / frame.f_90[0]) / value2->f_c;
    }
    frame.f_50[0] = frame.f_50[0] * frame.f_50[5];
    frame.f_14 = 0x3f800000;
    frame.f_50[4] = 0.0f;
    frame.f_30 = 0;
    frame.f_20 = 0;
    frame.f_50[1] = 0.0f;
    frame.f_2c = 0;
    frame.f_1c = 0;
    frame.f_50[2] = 0.0f;
    frame.f_38 = 0;
    frame.f_28 = 0x3f800000;
    frame.f_18 = 0;
    frame.f_50[3] = 0.0f;
    frame.f_34 = 0;
    frame.f_24 = 0;
    gen_callee_0034a9d4(frame.f_90, frame.f_50);
    gen_callee2_0034a734(value, frame.f_90);
  }
  return value;
}
