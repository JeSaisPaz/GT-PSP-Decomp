/* GT PSP EBOOT 0x002845a8 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_002845a8(GenObj_26_d_arg0_8ca78a *value, u8 *object2, u32 value3, GenObj_26_d_arg3_4bf539 *object4)
{
  GenFrame_002845a8 frame;
  GenObj_26_d_002845a8_ptr *entry;
  float fvalue;
  float fvalue2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_002845a8_ptr, object4->f_0);
  fvalue2 = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = GT_LOAD_FN(GenVfn_002845a8_1, GT_LOAD_P(GenVt_002845a8_ptr, entry->f_0)->f_54)(entry);
  gen_callee2_00293a6c(frame.f_30, fvalue <= fvalue2);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
