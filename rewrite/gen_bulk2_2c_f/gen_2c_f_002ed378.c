/* GT PSP EBOOT 0x002ed378 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002ed378(GenObj_2c_f_arg0_af20a2 *value)
{
  GenFrame_002ed378 frame;
  GenObj_2c_f_002ed378_ptr *entry;
  float fvalue;
  if (((u8) value->f_310) == '\0')
  {
    entry = GT_LOAD_P(GenObj_2c_f_002ed378_ptr, value->f_2b0);
    value->f_310_u8 = 1;
    if (entry == 0)
    {
      gen_callee_00352790(6, ((void *) value) + 0x2c0, 0, 1);
      fvalue = value->f_2e0;
    }
    else
    {
      GT_LOAD_FN(GenVfn_002ed378_1, GT_LOAD_P(GenVt_002ed378_ptr, entry->f_0)->f_c)(frame.f_50, entry, 0, gt_ptr_from_u32(0x1));
      gen_callee_0034a734(((void *) value) + 0x2c0, frame.f_50);
      gen_callee_0034cd70(((void *) value) + 0x2c0);
      fvalue = value->f_2e0;
    }
    value->f_300 = -fvalue;
    value->f_304 = -value->f_2e4;
    value->f_30c = 0;
    value->f_308 = -value->f_2e8;
  }
  return;
}
