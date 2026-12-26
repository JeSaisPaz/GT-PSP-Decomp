/* GT PSP EBOOT 0x0042e088 - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042e088(u32 value, GenObj_t17_arg1_dc0783 *value2, GenObj_t17_arg2_bb8d87 *object3)
{
  GenFrame_0042e088 frame;
  GenObj_t17_0042e088_ptr *entry;
  u32 result;
  (void) value;
  gen_callee_0042d9d8(value2, &frame.f_30);
  gen_callee_002910d0(frame.f_2c, 0, frame.f_30, 0x10);
  entry = GT_LOAD_P(GenObj_t17_0042e088_ptr, value2->f_4);
  result = GT_LOAD_P(GenObj_t17_GenObjNest_0042e088_1, frame.f_2c[0])->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b0);
  }
  GT_LOAD_FN(GenVfn_0042e088_1, GT_LOAD_P(GenVt_0042e088_ptr, entry->f_0)->f_110)(entry, result, frame.f_30);
  entry = GT_LOAD_P(GenObj_t17_0042e088_ptr, object3->f_0);
  if (entry == 0)
  {
    if (((void *) object3) != frame.f_2c)
    {
      gen_callee_00257ad8(object3, GT_LOAD_P(GenObj_t17_GenObjNest_0042e088_1, frame.f_2c[0]));
    }
  }
  else
  {
    GT_LOAD_FN(GenVfn_0042e088_2, GT_LOAD_P(GenVt_0042e088_ptr, entry->f_0)->f_f4)(entry, frame.f_2c);
  }
  return gen_callee_002579ec(frame.f_2c);
}
