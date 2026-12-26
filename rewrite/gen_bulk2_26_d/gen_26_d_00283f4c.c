/* GT PSP EBOOT 0x00283f4c - leaf helper */
#include "gen_bulk2_26_d.h"

void *gen_26_d_00283f4c(void *value, u32 value2, GenObj_26_d_arg2_9422f9 *object3)
{
  GenFrame_00283f4c frame;
  GenObj_26_d_00283f4c_ptr *entry;
  float fvalue;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_d_00283f4c_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = GT_LOAD_FN(GenVfn_00283f4c_1, GT_LOAD_P(GenVt_00283f4c_ptr, entry->f_0)->f_54)(entry);
  gen_callee2_00283eec(frame.f_20, fvalue);
  gen_callee2_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
