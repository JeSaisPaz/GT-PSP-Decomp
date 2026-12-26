/* GT PSP EBOOT 0x0028436c - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028436c(GenObj_26_d_arg0_4a082b *value, u8 *object2, u32 value3, GenObj_26_d_arg3_0e8e04 *object4)
{
  GenFrame_0028436c frame;
  GenObj_26_d_0028436c_ptr *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_0028436c_ptr, object4->f_0);
  fvalue2 = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = GT_LOAD_FN(GenVfn_0028436c_1, GT_LOAD_P(GenVt_0028436c_ptr, entry->f_0)->f_54)(entry);
  fvalue3 = gen_callee_00363720(fvalue2, fvalue);
  gen_callee2_00283eec(frame.f_30, fvalue3);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
