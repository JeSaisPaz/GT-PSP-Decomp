/* GT PSP EBOOT 0x00421ccc - leaf helper */
#include "gen_bulk2_3d_w.h"

u32 gen_3d_w_00421ccc(GenVt_00421ccc_value *value, u32 value2, u32 value3, void *value4)
{
  GenFrame_00421ccc frame;
  (void) value3;
  gen_callee2_00272abc(frame.f_2c, value4);
  gen_callee2_00272abc(frame.f_30, ((void *) value4) + 4);
  GT_LOAD_FN(GenVfn_00421ccc_1, value->f_14)(value2, frame.f_2c, frame.f_30);
  gen_callee_002579ec(frame.f_30);
  return gen_callee_002579ec(frame.f_2c);
}
