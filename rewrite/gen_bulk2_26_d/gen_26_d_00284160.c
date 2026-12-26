/* GT PSP EBOOT 0x00284160 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00284160(GenObj_26_d_arg0_8ca78a *value, u8 *object2, u32 value3, GenObj_26_d_arg3_5b893b *object4)
{
  GenFrame_00284160 frame;
  GenObj_26_d_00284160_ptr *entry;
  float fvalue;
  float fvalue2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_00284160_ptr, object4->f_0);
  fvalue2 = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_00284160_1, GT_LOAD_P(GenVt_00284160_ptr, entry->f_0)->f_54)(entry);
  gen_callee2_00283eec(frame.f_30, fvalue2 * fvalue);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
