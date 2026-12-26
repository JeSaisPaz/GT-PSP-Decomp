/* GT PSP EBOOT 0x00284488 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00284488(GenObj_26_d_arg0_8ca78a *value, u8 *object2, u32 value3, GenObj_26_d_arg3_fee5e8 *object4)
{
  GenFrame_00284488 frame;
  GenObj_26_d_00284488_ptr *entry;
  float fvalue;
  float fvalue2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_00284488_ptr, object4->f_0);
  fvalue2 = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = GT_LOAD_FN(GenVfn_00284488_1, GT_LOAD_P(GenVt_00284488_ptr, entry->f_0)->f_54)(entry);
  gen_callee2_00293a6c(frame.f_30, fvalue2 != fvalue);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
