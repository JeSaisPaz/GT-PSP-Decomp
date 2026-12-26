/* GT PSP EBOOT 0x00287108 - leaf helper */
#include "gen_bulk2_26_d.h"

void *gen_26_d_00287108(void *value, u32 value2, GenObj_26_d_arg2_b2a29d *object3)
{
  GenFrame_00287108 frame;
  GenObj_26_d_00287108_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_26_d_00287108_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  gen_26_d_new_double(frame.f_20, GT_LOAD_FN(GenVfn_00287108_1, GT_LOAD_P(GenVt_00287108_ptr, entry->f_0)->f_58)(entry));
  gen_callee2_00257a78(value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
